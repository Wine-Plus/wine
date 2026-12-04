/*
 * mscorwks stand-in
 *
 * Copyright 2026 Wine-Plus contributors
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
 */

#include <stdarg.h>

#include "windef.h"
#include "winbase.h"
#include "wine/debug.h"

WINE_DEFAULT_DEBUG_CHANNEL(mscoree);

/* Most of this library forwards to mscoree. That is right for Wine's own
 * mscoree. When an installer has brought Microsoft's .NET Framework, mscoree
 * is Microsoft's, which looks for the runtime libraries of the installed
 * versions and finds this one where the .NET 2.0 runtime would be. It then
 * passes shutdown and registration requests on to it, and forwarding those
 * would send each call back to where it came from, over and over, until the
 * stack of the calling thread is used up. */

static BOOL is_native_mscoree(void)
{
    /* Microsoft's mscoree is only a small loader for mscoreei */
    return GetModuleHandleW( L"mscoreei.dll" ) != NULL;
}

static void *get_mscoree_proc( const char *name )
{
    HMODULE module;

    if (is_native_mscoree()) return NULL;
    if (!(module = GetModuleHandleW( L"mscoree.dll" )) && !(module = LoadLibraryW( L"mscoree.dll" )))
        return NULL;
    return GetProcAddress( module, name );
}

void WINAPI CoEEShutDownCOM(void)
{
    void (WINAPI *func)(void) = get_mscoree_proc( "CoEEShutDownCOM" );

    TRACE( "\n" );
    if (func) func();
}

void WINAPI CorExitProcess( int exit_code )
{
    void (WINAPI *func)(int) = get_mscoree_proc( "CorExitProcess" );

    TRACE( "%d\n", exit_code );
    if (func) func( exit_code );
}

HRESULT WINAPI DllRegisterServerInternal( HINSTANCE instance, const WCHAR *version )
{
    TRACE( "%p, %s\n", instance, debugstr_w(version) );
    return S_OK;
}

HRESULT WINAPI DllUnregisterServerInternal(void)
{
    TRACE( "\n" );
    return S_OK;
}
