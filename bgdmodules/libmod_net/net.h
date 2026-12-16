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

/* --------------------------------------------------------------------------- */
/*
TODO: PS3
*/

#ifndef __NET_H
    #define __NET_H

    /* Los sockets estan en libbgdcore (bgdcore/net.h); aqui solo quedan los nombres de las constantes del lenguaje. */
    #include <bgdcore/net.h>

    #define NET_MODE_SERVER     BGC_NET_MODE_SERVER
    #define NET_MODE_CLIENT     BGC_NET_MODE_CLIENT
    #define NET_PROTO_UDP       BGC_NET_PROTO_UDP
    #define NET_PROTO_TCP       BGC_NET_PROTO_TCP

    #define NET_ERROR           BGC_NET_ERROR
    #define NET_TIMEOUT         BGC_NET_TIMEOUT
    #define NET_DISCONNECTED    BGC_NET_DISCONNECTED

#endif /* NET_H */
