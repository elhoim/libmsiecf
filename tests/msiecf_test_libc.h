/*
 * C library functions for testing
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined( _MSIECF_TEST_LIBC_H )
#define _MSIECF_TEST_LIBC_H

#include <common.h>

#include "msiecf_test_memory.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* The C library tests have the same requirements as the memory tests
 */
#if defined( HAVE_MSIECF_TEST_MEMORY ) && !defined( WINAPI )

#define HAVE_MSIECF_TEST_LIBC	1

#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) && !defined( WINAPI ) */

#if defined( HAVE_MSIECF_TEST_LIBC )

extern int msiecf_test_close_attempts_before_fail;

extern int msiecf_test_fclose_attempts_before_fail;

extern int msiecf_test_setvbuf_attempts_before_fail;

extern int msiecf_test_signal_attempts_before_fail;

#endif /* defined( HAVE_MSIECF_TEST_LIBC ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _MSIECF_TEST_LIBC_H ) */
