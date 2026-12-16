/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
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

/* BGD3: las listas son las de libbgdcore (misma estructura y comportamiento). */

#include <stddef.h>
#include "list.h"
#include <bgdcore/list.h>

typedef char list_layout_check[ ( sizeof( List ) == sizeof( bgc_list ) ) ? 1 : -1 ];

#define B( l ) ( ( bgc_list * ) ( l ) )

List * list_create( int max_poolsize ) { return ( List * ) bgc_list_create( max_poolsize ); }
void list_free( List * list, FreeFunction f ) { bgc_list_free( B( list ), f ); }
void list_empty( List * list, FreeFunction f ) { bgc_list_empty( B( list ), f ); }
void list_insertItem( List * list, void * data ) { bgc_list_insertItem( B( list ), data ); }
void list_removeItem( List * list, void * data, FreeFunction f ) { bgc_list_removeItem( B( list ), data, f ); }
void * list_walk( List * list, void ** context ) { return bgc_list_walk( B( list ), context ); }
int list_size( List * list ) { return bgc_list_size( B( list ) ); }
