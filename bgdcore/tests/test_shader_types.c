/* Clases de tipo de uniforme de shaders (bgdcore/gfx/shaders.h): escalar, vector, matriz. */
#include <stdio.h>
#include <bgdcore/bgdcore.h>
#include <bgdcore/gfx/shaders.h>

static int fails = 0;
#define CHECK(c) do { if ( !( c ) ) { printf( "FALLA linea %d: %s\n", __LINE__, #c ); fails++; } } while ( 0 )

int main( void ) {
    const int vec[] = { BGC_UNIFORM_INT_ARRAY, BGC_UNIFORM_INT2_ARRAY, BGC_UNIFORM_INT3_ARRAY, BGC_UNIFORM_INT4_ARRAY,
                        BGC_UNIFORM_UINT_ARRAY, BGC_UNIFORM_UINT2_ARRAY, BGC_UNIFORM_UINT3_ARRAY, BGC_UNIFORM_UINT4_ARRAY,
                        BGC_UNIFORM_FLOAT_ARRAY, BGC_UNIFORM_FLOAT2_ARRAY, BGC_UNIFORM_FLOAT3_ARRAY, BGC_UNIFORM_FLOAT4_ARRAY };
    const int sca[] = { BGC_UNIFORM_INT, BGC_UNIFORM_UINT, BGC_UNIFORM_FLOAT };
    for ( unsigned i = 0; i < sizeof vec / sizeof *vec; i++ ) {
        CHECK(  bgc_gfx_shader_type_is_vector( vec[i] ) );
        CHECK( !bgc_gfx_shader_type_is_scalar( vec[i] ) );
        CHECK( !bgc_gfx_shader_type_is_matrix( vec[i] ) );
    }
    for ( unsigned i = 0; i < sizeof sca / sizeof *sca; i++ ) {
        CHECK(  bgc_gfx_shader_type_is_scalar( sca[i] ) );
        CHECK( !bgc_gfx_shader_type_is_vector( sca[i] ) );
    }
    CHECK(  bgc_gfx_shader_type_is_integer_scalar( BGC_UNIFORM_INT ) );
    CHECK(  bgc_gfx_shader_type_is_integer_scalar( BGC_UNIFORM_UINT ) );
    CHECK( !bgc_gfx_shader_type_is_integer_scalar( BGC_UNIFORM_FLOAT ) );
    CHECK(  bgc_gfx_shader_type_is_matrix( BGC_UNIFORM_MATRIX ) );
    CHECK( !bgc_gfx_shader_type_is_vector( BGC_UNIFORM_MATRIX ) );
    CHECK( !bgc_gfx_shader_type_is_scalar( BGC_SHADER_IMAGE ) );
    CHECK( !bgc_gfx_shader_type_is_vector( BGC_SHADER_IMAGE ) );
    printf( fails ? "shader types: %d fallos\n" : "shader types OK\n", fails );
    return fails != 0;
}
