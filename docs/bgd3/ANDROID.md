# BGD3 en Android

## Requisitos

- JDK 17 (`javac`, `keytool`).
- SDK de Android: plataforma `android-36`, build-tools 35 o posterior, `platform-tools` (`adb`).
  `sdkmanager "platforms;android-36" "build-tools;36.0.0"`
- NDK 27 en `ANDROID_NDK`; `ANDROID_HOME` apuntando al SDK.

## 1. Preparar el devkit (una vez, o al cambiar las fuentes)

En este orden, desde la raíz de BGD3:

```sh
./vendor/build-android-deps.sh                          # SDL2, image, mixer, ogg, vorbis, theora (4 ABI) -> vendor/android/
cd vendor
for t in armv7a-linux-androideabi aarch64-linux-android i686-linux-android x86_64-linux-android; do
    ./build-sdl-gpu.sh $t vulkan                 # SDL_gpu
done
cd ..
./build.sh android                               # libbgd3core, módulos y bgd3i (4 ABI)
./build.sh linux                                 # bgd3c, con sus plantillas y descripciones de módulos
```

Tras editar un `.bgdn` o una plantilla hay que repetir `./build.sh linux`: `bgd3c` usa las copias de su build.

## 2. Compilar un juego

```sh
bgd3c -t android juego.prg              # APK de depuración (por defecto)
bgd3c -t android --release juego.prg    # APK y AAB firmados
adb install -r out/android/juego.apk
```

| modo | sale | firmado con | para qué |
|---|---|---|---|
| depuración | `.apk` | `~/.android/debug.keystore` (se crea sola) | probar y pasarlo a mano |
| `--release` | `.apk` y `.aab` | la clave de cada usuario | distribuir; el `.aab` solo sirve para subirlo a Google Play |

Las dos llevan `arm64-v8a`, `armeabi-v7a` y `x86_64`. Para probar más rápido: `ANDROID_ABI=arm64-v8a`.
La depuración sin anuncios ni compras usa solo las herramientas del SDK; con ellos, o en `--release`, usa Gradle
(la primera vez descarga sus dependencias).

Solo entran en el APK los recursos citados en las cadenas del programa y los de `resources.list` (ver `PROYECTO_C.md`).

### Qué va dentro del APK

Un juego compilado desde C lleva el motor (con anuncios, recompensas y compras) **dentro de `libmain.so`**, enlazado desde
`libbgd3core_static.a`, sin símbolos ni funciones `bgc_` exportadas: no hay un `.so` del motor que sustituir. Aparte van
SDL y las librerías de imagen, sonido y vídeo. El intérprete (APK con DCB) sigue con bibliotecas sueltas.

Esto dificulta la manipulación, no la impide: la parte Java (`AdsModule`, `IAPModule` en `classes.dex`) se puede modificar.

## 3. Firma

No hace falta cuenta de Google para firmar ni para instalar un APK. El repositorio no contiene ninguna clave.

- La primera vez con `--release`, sin `android_keystore`, se crea `~/.config/bgd3/android.keystore` preguntando la
  contraseña (6 caracteres o más). Sirve para todos los juegos del usuario.
- Para usar otra: `android_keystore=` (ruta relativa al juego o absoluta) y `android_keyalias=` en `package.ini`. Debe existir:
  `keytool -genkeypair -keystore juego.keystore -alias bgd3 -keyalg RSA -keysize 2048 -validity 10000`
- La contraseña no se escribe en ningún fichero. Se pide por la terminal o va en `BGD_KEYSTORE_PASS`
  (`BGD_KEY_PASS` si la de la clave es distinta).
- **Guardar copia de la clave y la contraseña**: sin ellas no se puede actualizar lo ya publicado.
- No subir la clave a un repositorio.

## 4. package.ini

Se crea junto al juego la primera vez (`<juego>.package.ini` si la carpeta tiene varios programas).

| clave | vacío |
|---|---|
| `title` | nombre del programa |
| `version` | `1.0` |
| `android_package` | `com.bgd3.<juego>`; cambiarlo antes de publicar y no tocarlo después |
| `android_version_code` | `1`; debe subir en cada versión publicada |
| `android_icon` | icono de la plantilla (PNG, 512x512) |
| `android_keystore`, `android_keyalias` | ver «Firma» |
| `android_abis` | `arm64-v8a,armeabi-v7a,x86_64` |
| `android_admob_app_id` | el de prueba de Google |

Las variables `BGD_APP_NAME`, `BGD_VERSION`, `BGD_VERSION_CODE`, `BGD_ANDROID_PACKAGE`, `BGD_ICON`, `BGD_KEYSTORE`,
`BGD_KEYALIAS` y `BGD_ADMOB_APP_ID` mandan sobre `package.ini`.

## 5. En el juego

- **Pantalla completa:** siempre, se pida o no `MODE_FULLSCREEN`; las barras del sistema salen deslizando desde el borde.
- **Botón atrás:** llega como `_ESC`.
- **`say()` / `say_fast()`:** salen en `adb logcat -s bgd3`.
- **Proporción:** `screen.scale_resolution_aspectratio = SRA_PRESERVE;` (sin ella la imagen se estira a la pantalla).
- **Anuncios y compras:** `libmod_ads` y `libmod_iap` (ejemplos `examples/28-ads`, `29-ads-consent`, `30-ads-rewarded` y `31-iap-test`). Con el ID de prueba
  no se cobra. Las compras reales necesitan la app registrada en Google Play y productos creados allí.

## 6. Publicar en Google Play

Hace falta una cuenta de desarrollador (pago único de Google). Antes: `android_package` y `title` propios, icono,
`android_version_code` y el ID de AdMob si lleva anuncios. Se sube el `.aab` de `--release`. BGD3 compila con API 36
y bibliotecas de 16 KB de página, que Play exige.

## Problemas

| síntoma | causa |
|---|---|
| `falta la plataforma android-36` | instalarla con `sdkmanager` |
| fallo de compilación | detalle en el `build.log` del proyecto generado |
| el juego no encuentra un fichero | añadirlo a `resources.list` |
| no actualiza la app instalada (`INSTALL_FAILED_UPDATE_INCOMPATIBLE`) | cambió la clave (depuración ↔ `--release`): desinstalar antes, se pierden sus datos |

## Consentimiento de anuncios

Si el juego llama a `ADS_CHECK_CONSENT()`, no se cargan anuncios mientras falte el consentimiento. Para ver el formulario
sin estar en Europa (solo APK de depuración), lanzar la app así y tomar el identificador que escribe UMP en `logcat`
(la primera vez vale cualquier texto):

    adb shell am start -n <paquete>/.Activity_<juego> --es bgd3_consent <id>

## Android 15 o posterior

La ventana ocupa toda la pantalla: `SDLActivity` deja libre el sitio de las barras y del recorte de la cámara (solo desde
API 35). El gesto atrás entrega la tecla en un instante; se mantiene pulsada 100 ms para que `key(_ESC)` la vea.
