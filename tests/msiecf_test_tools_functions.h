/*
 * Functions for testing the tools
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

#if !defined( _MSIECF_TEST_TOOLS_FUNCTIONS_H )
#define _MSIECF_TEST_TOOLS_FUNCTIONS_H

#include <common.h>
#include <file_stream.h>
#include <types.h>

#include "msiecf_test_libc.h"

#if defined( __cplusplus )
extern "C" {
#endif

int msiecf_test_tools_write_file(
     const char *filename,
     const uint8_t *data,
     size_t data_size );

int msiecf_test_tools_create_empty_file(
     const char *filename );

int msiecf_test_tools_stream_contains(
     FILE *stream,
     const char *string );

#if defined( HAVE_MSIECF_TEST_LIBC )

int msiecf_test_tools_stream_empty(
     FILE *stream );

int msiecf_test_tools_restore(
     int *saved_descriptors );

int msiecf_test_tools_redirect(
     FILE *stream,
     int *saved_descriptors );

#endif /* defined( HAVE_MSIECF_TEST_LIBC ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _MSIECF_TEST_TOOLS_FUNCTIONS_H ) */
