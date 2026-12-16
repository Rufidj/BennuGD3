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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef TARGET_BEOS
#include <posix/assert.h>
#else
#include <assert.h>
#endif

#include "offsets.h"
#include "bgdrtm.h"
#include "sysprocs_p.h"
#include "instance.h"
#include "bgd_dispatch.h"
#include <bgdcore/bgdcore.h>
#include "xstrings.h"

/* ---------------------------------------------------------------------- */
/* Instance management module, with initialization and destruction        */
/* functions, duplication, etc.                                           */
/* ---------------------------------------------------------------------- */

#define HASH(id)            (uint64_t)((id)&0x0000ffff)
#define HASH_INSTANCE(id)   (uint64_t)(((( uint64_t )( intptr_t )(id)) >> 2 ) & 0x0000ffff)
#define HASH_SIZE           65536

INSTANCE ** hashed_by_instance = NULL;
INSTANCE ** hashed_by_type = NULL;

INSTANCE * first_instance = NULL;

/* Priority lists */




/* ---------------------------------------------------------------------- */
/* By id                                                                  */
/* ---------------------------------------------------------------------- */


/* ---------------------------------------------------------------------- */


/* ---------------------------------------------------------------------- */
/* By instance                                                            */
/* ---------------------------------------------------------------------- */

void instance_add_to_list_by_instance( INSTANCE * r ) {
    unsigned int hash = HASH_INSTANCE( r );

    if ( !hashed_by_instance ) hashed_by_instance = calloc( HASH_SIZE, sizeof( INSTANCE * ) );

    r->prev_by_instance = NULL;
    r->next_by_instance = hashed_by_instance[hash];
    if ( r->next_by_instance ) r->next_by_instance->prev_by_instance = r;
    hashed_by_instance[hash] = r;
}

/* ---------------------------------------------------------------------- */

void instance_remove_from_list_by_instance( INSTANCE * r ) {
    unsigned int hash = HASH_INSTANCE( r );

    if ( r->prev_by_instance ) r->prev_by_instance->next_by_instance = r->next_by_instance;
    if ( r->next_by_instance ) r->next_by_instance->prev_by_instance = r->prev_by_instance;

    if ( hashed_by_instance[hash] == r ) hashed_by_instance[hash] = r->next_by_instance;
}

/* ---------------------------------------------------------------------- */
/* By type                                                                */
/* ---------------------------------------------------------------------- */

void instance_add_to_list_by_type( INSTANCE * r, uint64_t itype ) {
    unsigned int hash = HASH( itype );

    if ( !hashed_by_type ) hashed_by_type = calloc( HASH_SIZE, sizeof( INSTANCE * ) );

    r->prev_by_type = NULL;
    r->next_by_type = hashed_by_type[hash];
    if ( r->next_by_type ) r->next_by_type->prev_by_type = r;
    hashed_by_type[hash] = r;
}

/* ---------------------------------------------------------------------- */

void instance_remove_from_list_by_type( INSTANCE * r, uint64_t itype ) {
    unsigned int hash = HASH( itype );

    if ( r->prev_by_type ) r->prev_by_type->next_by_type = r->next_by_type;
    if ( r->next_by_type ) r->next_by_type->prev_by_type = r->prev_by_type;

    if ( hashed_by_type[hash] == r ) hashed_by_type[hash] = r->next_by_type;
}

/* ---------------------------------------------------------------------- */
/* By priority                                                            */
/* ---------------------------------------------------------------------- */


/* ---------------------------------------------------------------------- */


/* ---------------------------------------------------------------------- */

/*
 *  FUNCTION : instance_dirty
 *
 *  Adds an instance to the dirty instances list. This is a list of all
 *  instances which priority changed since the last execution.
 *
 *  PARAMS :
 *      i               Pointer to the instance
 *
 *  RETURN VALUE :
 *      None
 */

void instance_dirty( INSTANCE * i ) {
    bgc_instance_reprioritize( BGD_INSTANCE( i ) );
    i->last_priority = LOCINT64( i, PRIORITY );
}

/* ---------------------------------------------------------------------- */

/*
 *  FUNCTION : instance_get
 *
 *  Returns a instance, given its ID.
  *
 *  PARAMS :
 *      id              Integer ID of the instance
 *
 *  RETURN VALUE :
 *      Pointer to the found instance or NULL if not found
 */

/* Como la tabla hash por id de BGD2: solo cuentan los 16 bits bajos (hay codigo que lo llama con valores que no son ids) */
INSTANCE * instance_get( int64_t id ) {
    bgc_instance * o;
    if ( !id ) return NULL;
    o = bgc_instance_get( BGC_FIRST_INSTANCE_ID + ( id & 0xffff ) );
    return o ? ( INSTANCE * ) o->user : NULL;
}


/* Se llama al destruir el objeto, con la instancia aun entera y STATUS_RUNNING: ganchos de los modulos y cadenas */
static void instance_on_destroy( bgc_instance * o ) {
    INSTANCE * r = ( INSTANCE * ) o->user;
    int n;

    if ( instance_destroy_hook_count )
        for ( n = 0; n < instance_destroy_hook_count; n++ )
            instance_destroy_hook_list[n]( r );

    for ( n = 0; n < r->proc->string_count; n++ ) string_discard( PRIQWORD( r, r->proc->strings[n] ) ); /* Private strings */
    for ( n = 0; n < r->proc->pubstring_count; n++ ) string_discard( PUBQWORD( r, r->proc->pubstrings[n] ) ); /* Public strings */
    for ( n = 0; n < local_strings; n++ ) string_discard( LOCQWORD( r, localstr[n] ) ); /* Local strings */
}

/* Crea el objeto del core sobre la memoria de locals de la instancia. 0 si no quedan ids. */
static int instance_create_object( INSTANCE * r, INSTANCE * father, int64_t type, int inherit ) {
    bgc_instance_desc d;

    if ( !bgc_is_initialized() && bgc_init( NULL ) != 0 ) return 0;

    memset( &d, 0, sizeof d );
    d.flags       = inherit ? BGC_INSTANCE_INHERIT : 0;
    d.type        = type;
    d.father      = father ? BGD_INSTANCE( father ) : NULL;
    d.header      = ( bgc_header * ) r->locdata;
    d.user        = r;
    d.flags      |= BGC_INSTANCE_MANUAL_EXIT;            /* el interprete gestiona la muerte (ONEXIT es bytecode) */
    d.exec        = bgd_instance_exec;
    d.on_pre_exec = bgd_instance_pre_exec;
    d.on_destroy  = instance_on_destroy;

    r->core_instance = bgc_instance_create( &d );
    return r->core_instance != NULL;
}

static void instance_free( INSTANCE * r ) {
    free( r->locdata );
    free( r->pubdata );
    free( r->pridata );
    free( r );
}

/* ---------------------------------------------------------------------- */

/*
 *  FUNCTION : instance_duplicate
 *
 *  Create a copy of an instance, using the same local/private data
 *    - Updates the instance list, adding the new instance
 *    - Marks all local and private strings
 *    - Updates all parents local family variables
 *
 *  The new instance uses the same code pointer as the father
 *  (it begins execution at the same line, instead of the first one)
 *
 *  PARAMS :
 *      father          Pointer to the original instance
 *
 *  RETURN VALUE :
 *      Pointer to the new instance
 */

INSTANCE * instance_duplicate( INSTANCE * father ) {
    INSTANCE * r;
    uint64_t itype;
    int n;


    r = ( INSTANCE * ) calloc( 1, sizeof( INSTANCE ) );
    assert( r );

    r->pridata          = ( int64_t * ) malloc( father->private_size + sizeof( int64_t ) );
    r->pubdata          = ( int64_t * ) malloc( father->public_size + sizeof( int64_t ) );
    r->locdata          = ( int64_t * ) malloc( local_size + sizeof( int64_t ) );
    r->code             = father->code;
    r->codeptr          = father->codeptr;
    r->exitcode         = father->exitcode;
    r->errorcode        = father->errorcode;
    r->err_depth        = 0;
    r->err_resume       = NULL;
    r->proc             = father->proc;
    r->call_level       = father->call_level;

    r->switchval        = 0;
    r->switchval_string = 0;
    r->cased            = 0;

    r->breakpoint       = 0;

    r->private_size     = father->private_size;
    r->public_size      = father->public_size;
    r->first_run        = 1;

    if ( father->private_size > 0 ) memcpy( r->pridata, father->pridata, r->private_size );
    if ( father->public_size > 0 ) memcpy( r->pubdata, father->pubdata, r->public_size );
    if ( local_size > 0 ) memcpy( r->locdata, father->locdata, local_size );

    /* Initializes hierarchy data */

    /* Creates the clone process as if it were called by the parent */

    itype = LOCQWORD( father, PROCESS_TYPE );

    if ( !instance_create_object( r, father, itype, 1 ) ) {
        instance_free( r );
        return NULL;
    }

    for ( n = 0; n < r->proc->string_count; n++ ) string_use( PRIQWORD( r, r->proc->strings[n] ) );  /* Strings privadas */
    for ( n = 0; n < r->proc->pubstring_count; n++ ) string_use( PUBQWORD( r, r->proc->pubstrings[n] ) ); /* Strings publicas */
    for ( n = 0; n < local_strings; n++ ) string_use( LOCQWORD( r, localstr[n] ) ); /* Strings locales */

    r->prev = NULL;
    r->next = first_instance;
    if ( first_instance ) first_instance->prev = r;
    first_instance = r;

    instance_add_to_list_by_instance( r );
    instance_add_to_list_by_type( r, itype );
    r->last_priority = LOCINT64( r, PRIORITY );

    /* The called_by pointer should be set only when the caller
     * is waiting for this process to return */

    r->called_by = NULL;

    r->stack = malloc( father->stack[0] );
    memmove(r->stack, father->stack, ( void * ) father->stack_ptr - ( void * ) father->stack );
    r->stack_ptr = &r->stack[1];

    /* Initialize list pointers */

    LOCQWORD( r, STATUS ) = STATUS_RUNNING;

    if ( instance_create_hook_count )
        for ( n = 0; n < instance_create_hook_count; n++ )
            instance_create_hook_list[n]( r );

    return r;
}

/* ---------------------------------------------------------------------- */

/*
 *  FUNCTION : instance_new
 *
 *  Create a new instance, using the default local/private data
 *    - Updates the instance list, adding the new instance
 *    - Marks all local and private strings
 *    - Updates all parents local family variables
 *
 *  PARAMS :
 *      proc            Pointer to the procedure definition
 *      father          Pointer to the father instance (may be NULL)
 *
 *  RETURN VALUE :
 *      Pointer to the new instance
 */

INSTANCE * instance_new( PROCDEF * proc, INSTANCE * father ) {
    INSTANCE * r;
    int n;


    r = ( INSTANCE * ) calloc( 1, sizeof( INSTANCE ) );
    assert( r );

    r->pridata          = ( int64_t * ) malloc( proc->private_size + sizeof( int64_t ) );
    r->pubdata          = ( int64_t * ) malloc( proc->public_size + sizeof( int64_t ) );
    r->locdata          = ( int64_t * ) malloc( local_size + sizeof( int64_t ) );
    r->code             = proc->code;
    r->codeptr          = proc->code;
    r->exitcode         = proc->exitcode;
    r->errorcode        = proc->errorcode;
    r->err_depth        = 0;
    r->err_resume       = NULL;
    r->proc             = proc;
    r->call_level       = 0;

    r->switchval        = 0;
    r->switchval_string = 0;
    r->cased            = 0;

    r->breakpoint       = 0;

    r->private_size     = proc->private_size;
    r->public_size      = proc->public_size;
    r->first_run        = 1;

    if ( proc->private_size > 0 ) memcpy( r->pridata, proc->pridata, proc->private_size );
    if ( proc->public_size > 0 ) memcpy( r->pubdata, proc->pubdata, proc->public_size );
    if ( local_size > 0 ) memcpy( r->locdata, localdata, local_size );

    /* Initializes hierarchy data */

    if ( !instance_create_object( r, father, proc->type, 0 ) ) {
        instance_free( r );
        return NULL;
    }

    for ( n = 0; n < proc->string_count; n++ ) string_use( PRIQWORD( r, proc->strings[n] ) );  /* Private strings */
    for ( n = 0; n < proc->pubstring_count; n++ ) string_use( PUBQWORD( r, proc->pubstrings[n] ) ); /* Public strings */
    for ( n = 0; n < local_strings; n++ ) string_use( LOCQWORD( r, localstr[n] ) ); /* Local strings */

    r->prev = NULL;
    r->next = first_instance;
    if ( first_instance ) first_instance->prev = r;
    first_instance = r;

    instance_add_to_list_by_instance( r );
    instance_add_to_list_by_type( r, proc->type );
    r->last_priority = 0;

    /* The called_by pointer should be set only when the caller
     * is waiting for this process to return */

    r->called_by = NULL;

    r->stack = malloc( STACK_SIZE );
    r->stack_ptr = &r->stack[1];
    r->stack[0] = STACK_SIZE;

    /* Initialize list pointers */

    LOCQWORD( r, STATUS ) = STATUS_RUNNING;

    if ( instance_create_hook_count )
        for ( n = 0; n < instance_create_hook_count; n++ )
            instance_create_hook_list[n]( r );

    return r;
}

/* ---------------------------------------------------------------------- */

INSTANCE * instance_getfather( INSTANCE * i ) {
    return instance_get( LOCQWORD( i, FATHER ) );
}

/* ---------------------------------------------------------------------- */

INSTANCE * instance_getson( INSTANCE * i ) {
    return instance_get( LOCQWORD( i, SON ) );
}

/* ---------------------------------------------------------------------- */

INSTANCE * instance_getbigbro( INSTANCE * i ) {
    return instance_get( LOCQWORD( i, BIGBRO ) );
}

/* ---------------------------------------------------------------------- */

INSTANCE * instance_getsmallbro( INSTANCE * i ) {
    return instance_get( LOCQWORD( i, SMALLBRO ) );
}

/* ---------------------------------------------------------------------- */

/*
 *  FUNCTION : instance_destroy
 *
 *  Destroy an instance, effectively
 *    - Updates any instance list, removing the given instance
 *    - Discards all local and private strings
 *    - Updates all parents local family variables
 *    - Frees any memory involved
 *
 *  PARAMS :
 *      r           Pointer to the instance
 *
 *  RETURN VALUE :
 *      None
 */

void instance_destroy( INSTANCE * r ) {
    /* El core fuerza STATUS_RUNNING, llama a instance_on_destroy y reengancha padre y hermanos */
    bgc_instance_destroy( BGD_INSTANCE( r ) );

    /* Remove the instance from the lists */

    if ( r->prev ) r->prev->next = r->next;
    if ( r->next ) r->next->prev = r->prev;

    if ( first_instance == r ) first_instance = r->next;

    instance_remove_from_list_by_instance( r );
    instance_remove_from_list_by_type( r, LOCQWORD( r, PROCESS_TYPE ) );

    free( r->stack );
    instance_free( r );
}

/* ---------------------------------------------------------------------- */

/*
 *  FUNCTION : instance_destroy_all
 *
 *  Destroy all instances. Simply calls instance_destroy
 *  for any and every instance in existence.
 *
 *  PARAMS :
 *      except          Don't destroy this instance (used for LET_ME_ALONE)
 *
 *  RETURN VALUE :
 *      None
 */

void instance_destroy_all( INSTANCE * except ) {
    INSTANCE * i, * next;

    i = first_instance;
    while ( i ) {
        next = i->next;
        if ( i != except ) instance_destroy( i );
        i = next;
    }
}

/* ---------------------------------------------------------------------- */

/*
 *  FUNCTION : instance_exists
 *
 *  Given an instance pointer, returns TRUE if it is still valid.
 *
 *  PARAMS :
 *      i               Pointer to the instance
 *
 *  RETURN VALUE :
 *      1 if the instance pointer is in the global instance list, 0 otherwise
 */

int instance_exists( INSTANCE * r ) {
    INSTANCE * i;
    if ( !hashed_by_instance || !r ) return 0;
    i = hashed_by_instance[HASH_INSTANCE( r )];
    while ( i ) {
        if ( r == i ) return 1;
        i = i->next_by_instance;
    }
    return 0;
}


/* ---------------------------------------------------------------------- */

/*
 *  FUNCTION : instance_get_by_type
 *
 *  Returns a instance, given its type.
 *
 *  PARAMS :
 *      type            Integer type of the first instance
 *      context         Pointer to an INSTANCE * use as context (internal use)
 *
 *  RETURN VALUE :
 *      Pointer to the found instance or NULL if not found
 */

/*
context = NULL = start scan
context = pointer = continue scan
context = -1 = end scan
*/

INSTANCE * instance_get_by_type( uint64_t itype, INSTANCE ** context ) {
    INSTANCE * i;

    if ( !context || !hashed_by_type || !itype /* || itype >= FIRST_INSTANCE_ID */ ) return NULL;

    if ( !*context ) /* start scan */
        i = hashed_by_type[HASH( itype )];
    else if ( ( i = *context ) == ( INSTANCE * ) -1 ) /* End scan */
        return ( *context = NULL );

    if ( i ) /* Valid instance, continue scan */
    {
        if ( i->next_by_type )
            *context = i->next_by_type;
        else
            *context = ( INSTANCE * ) -1; /* Next call will be "end scan" */

        return i;
    }

    /* Here only if hashed_by_type[HASH( itype )] is NULL */
    return ( *context = NULL ); /* return is null, then end scan */
}

/* ---------------------------------------------------------------------- */


/* ---------------------------------------------------------------------- */
