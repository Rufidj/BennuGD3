/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Copyright (C) 2002-2006 Fenix Team (Fenix)
 *  Copyright (C) 1999-2002 José Luis Cebrián Pagüe (Fenix)
 *
 *  This file is part of Bennu Game Development
 *
 *  This software is provided 'as-is', without any express or implied
 *  warranty. In no event will the authors be held liable for any damages
 *  arising from the use of this software.
 *
 *  Permission is granted to anyone to use this software for any purpose,
 *  including commercial applications, and to alter it and redistribute it
 *  freely, subject to the following restrictions:
 *
 *     1. The origin of this software must not be misrepresented; you must not
 *     claim that you wrote the original software. If you use this software
 *     in a product, an acknowledgment in the product documentation would be
 *     appreciated but is not required.
 *
 *     2. Altered source versions must be plainly marked as such, and must not be
 *     misrepresented as being the original software.
 *
 *     3. This notice may not be removed or altered from any source
 *     distribution.
 *
 */

/* BGD3: los directorios son los de libbgdcore (comparados con BGD2 en bgdcore/tests). __DIR_ST es un bgc_dir (su primer campo,
 * `path`, es lo unico que usan los modulos) y __DIR_FILEINFO_ST tiene los mismos campos que bgc_dir_info. */

#include <stddef.h>
#include "dirs.h"
#include <bgdcore/dir.h>

typedef char dir_info_size_check[ ( sizeof( __DIR_FILEINFO_ST ) == sizeof( bgc_dir_info ) ) ? 1 : -1 ];
typedef char dir_info_mtime_check[ ( offsetof( __DIR_FILEINFO_ST, mtime ) == offsetof( bgc_dir_info, mtime ) ) ? 1 : -1 ];
typedef char dir_info_path_check[ ( offsetof( __DIR_FILEINFO_ST, path ) == offsetof( bgc_dir_info, path ) && offsetof( __DIR_FILEINFO_ST, filename ) == offsetof( bgc_dir_info, filename ) ) ? 1 : -1 ];

char * dir_path_convert( const char * dir ) { return bgc_dir_path_convert( dir ); }
char * dir_current( void ) { return bgc_dir_current(); }
int dir_change( const char * dir ) { return bgc_dir_change( dir ); }
int dir_create( const char * dir ) { return bgc_dir_create( dir ); }
int dir_delete( const char * dir ) { return bgc_dir_delete( dir ); }
int dir_deletefile( const char * filename ) { return bgc_dir_deletefile( filename ); }
__DIR_ST * dir_open( const char * path ) { return ( __DIR_ST * ) bgc_dir_open( path ); }
void dir_close( __DIR_ST * dir ) { bgc_dir_close( ( bgc_dir * ) dir ); }
__DIR_FILEINFO_ST * dir_read( __DIR_ST * dir ) { return ( __DIR_FILEINFO_ST * ) bgc_dir_read( ( bgc_dir * ) dir ); }
