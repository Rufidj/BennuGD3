# Herramientas de PS4 con Vulkan. Todo vive en BGD_PS4_KIT (ps4-kit/, tree/ con Mesa y el sysroot, glslang/, tools/).
export BGD_PS4_KIT=${BGD_PS4_KIT:-$HOME/ps4dev/ps4kit}
export PS4_KIT_DIR=$BGD_PS4_KIT/ps4-kit
export PSB=$BGD_PS4_KIT/tree
export PS4_SYSROOT=$PSB/sysroot
if [ -z "$OPENORBIS" ]; then
    OPENORBIS=/opt/pacbrew/ps4/openorbis
    [ -d "$OPENORBIS" ] || OPENORBIS=$HOME/ps4dev/root/opt/pacbrew/ps4/openorbis
fi
export OPENORBIS OO_PS4_TOOLCHAIN=$OPENORBIS
export CLANG_VER=${CLANG_VER:-21}
export PATH=$BGD_PS4_KIT/tools:$PATH
