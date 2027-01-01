/*
 * Library file type test program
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

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "msiecf_test_functions.h"
#include "msiecf_test_getopt.h"
#include "msiecf_test_libbfio.h"
#include "msiecf_test_libc.h"
#include "msiecf_test_libcerror.h"
#include "msiecf_test_libclocale.h"
#include "msiecf_test_libmsiecf.h"
#include "msiecf_test_libuna.h"
#include "msiecf_test_macros.h"
#include "msiecf_test_memory.h"
#include "msiecf_test_rwlock.h"
#include "msiecf_test_unused.h"

#include "../libmsiecf/libmsiecf_definitions.h"
#include "../libmsiecf/libmsiecf_file.h"

#if !defined( LIBMSIECF_HAVE_BFIO )

LIBMSIECF_EXTERN \
int libmsiecf_file_open_file_io_handle(
     libmsiecf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libmsiecf_error_t **error );

#endif /* !defined( LIBMSIECF_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make msiecf_test_file generate verbose output
#define MSIECF_TEST_FILE_VERBOSE
 */

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_file_open_source(
     libmsiecf_file_t **file,
     const system_character_t *source,
     libcerror_error_t **error )
{
	static char *function = "msiecf_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( libmsiecf_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libmsiecf_file_open_wide(
	          *file,
	          source,
	          LIBMSIECF_OPEN_READ,
	          error );
#else
	result = libmsiecf_file_open(
	          *file,
	          source,
	          LIBMSIECF_OPEN_READ,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libmsiecf_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_file_close_source(
     libmsiecf_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "msiecf_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( libmsiecf_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( libmsiecf_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libmsiecf_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libmsiecf_file_t *file          = NULL;
	int result                      = 0;

#if defined( HAVE_MSIECF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_file_initialize(
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file = (libmsiecf_file_t *) 0x12345678UL;

	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file = NULL;

#if defined( HAVE_MSIECF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmsiecf_file_initialize with malloc failing
		 */
		msiecf_test_malloc_attempts_before_fail = test_number;

		result = libmsiecf_file_initialize(
		          &file,
		          &error );

		if( msiecf_test_malloc_attempts_before_fail != -1 )
		{
			msiecf_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				libmsiecf_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			MSIECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MSIECF_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			MSIECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libmsiecf_file_initialize with memset failing
		 */
		msiecf_test_memset_attempts_before_fail = test_number;

		result = libmsiecf_file_initialize(
		          &file,
		          &error );

		if( msiecf_test_memset_attempts_before_fail != -1 )
		{
			msiecf_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				libmsiecf_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			MSIECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MSIECF_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			MSIECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_free function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libmsiecf_file_free(
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_open function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libmsiecf_file_t *file   = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = msiecf_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libmsiecf_file_open(
	          file,
	          narrow_source,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_file_open(
	          NULL,
	          narrow_source,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open(
	          file,
	          NULL,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open(
	          file,
	          narrow_source,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open(
	          file,
	          narrow_source,
	          LIBMSIECF_OPEN_WRITE,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open(
	          file,
	          narrow_source,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libmsiecf_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libmsiecf_file_t *file   = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = msiecf_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libmsiecf_file_open_wide(
	          file,
	          wide_source,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_file_open_wide(
	          NULL,
	          wide_source,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_wide(
	          file,
	          NULL,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_wide(
	          file,
	          wide_source,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_wide(
	          file,
	          wide_source,
	          LIBMSIECF_OPEN_WRITE,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_wide(
	          file,
	          wide_source,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Builds a synthetic in-memory MSIECF file with allocated and recovered items
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_file_build_synthetic_data(
     uint8_t *data,
     size_t data_size )
{
	if( ( data == NULL )
	 || ( data_size < 0x5000 ) )
	{
		return( -1 );
	}
	if( memory_set(
	     data,
	     0,
	     data_size ) == NULL )
	{
		return( -1 );
	}
	/* File header (72 bytes)
	 */
	if( memory_copy(
	     data,
	     "Client UrlCache MMF Ver 5.2",
	     28 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 0x5000 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 0x4000 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 36 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 40 ] ),
	 16 );

	/* Cache directory table at offset 72 (0x48): 2 directories
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 72 ] ),
	 2 );
	if( memory_copy(
	     &( data[ 80 ] ),
	     "DIR00001",
	     8 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     &( data[ 92 ] ),
	     "DIR00002",
	     8 ) == NULL )
	{
		return( -1 );
	}
	/* Allocation table bitmap at offset 0x250:
	 * blocks 0..15 allocated (0x4000..0x47ff), blocks 16..31 unallocated (0x4800..0x4fff)
	 */
	data[ 0x250 ] = 0xff;
	data[ 0x251 ] = 0xff;

	/* HASH record at 0x4000 (1 block)
	 */
	data[ 0x4000 ] = 'H';
	data[ 0x4001 ] = 'A';
	data[ 0x4002 ] = 'S';
	data[ 0x4003 ] = 'H';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4004 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4010 ] ),
	 0x12345600UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4014 ] ),
	 0x4080 );

	/* Allocated URL record at 0x4080 (2 blocks = 256 bytes)
	 */
	data[ 0x4080 ] = 'U';
	data[ 0x4081 ] = 'R';
	data[ 0x4082 ] = 'L';
	data[ 0x4083 ] = ' ';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4084 ] ),
	 2 );
	/* location offset = 104 (0x68)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4080 + 52 ] ),
	 104 );
	if( memory_copy(
	     &( data[ 0x4080 + 104 ] ),
	     "http://example.com/",
	     20 ) == NULL )
	{
		return( -1 );
	}
	/* Allocated REDR record at 0x4180 (1 block = 128 bytes)
	 */
	data[ 0x4180 ] = 'R';
	data[ 0x4181 ] = 'E';
	data[ 0x4182 ] = 'D';
	data[ 0x4183 ] = 'R';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4184 ] ),
	 1 );
	if( memory_copy(
	     &( data[ 0x4180 + 16 ] ),
	     "http://redirect.example.com/",
	     29 ) == NULL )
	{
		return( -1 );
	}
	/* Unallocated (recovered) REDR record at 0x4800 (1 block = 128 bytes)
	 */
	data[ 0x4800 ] = 'R';
	data[ 0x4801 ] = 'E';
	data[ 0x4802 ] = 'D';
	data[ 0x4803 ] = 'R';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4804 ] ),
	 1 );
	if( memory_copy(
	     &( data[ 0x4800 + 16 ] ),
	     "http://recovered.example.com/",
	     30 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the libmsiecf_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_open_file_io_handle(
     const system_character_t *source )
{
	uint8_t empty_data[ 64 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmsiecf_file_t *file           = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	source_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          source_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          source_length,
	          &error );
#endif
	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open with unopened file IO handle
	 */
	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_WRITE,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already open
	 */
	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_close(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open with invalid file data (triggers on_error close)
	 */
	if( memory_set(
	     empty_data,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          empty_data,
	          64,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_close function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	libmsiecf_file_t *file   = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libmsiecf_file_close(
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_close(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_open and libmsiecf_file_close functions
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libmsiecf_file_t *file   = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libmsiecf_file_open_wide(
	          file,
	          source,
	          LIBMSIECF_OPEN_READ,
	          &error );
#else
	result = libmsiecf_file_open(
	          file,
	          source,
	          LIBMSIECF_OPEN_READ,
	          &error );
#endif

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_file_close(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libmsiecf_file_open_wide(
	          file,
	          source,
	          LIBMSIECF_OPEN_READ,
	          &error );
#else
	result = libmsiecf_file_open(
	          file,
	          source,
	          LIBMSIECF_OPEN_READ,
	          &error );
#endif

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_file_close(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_signal_abort(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_signal_abort(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_file_signal_abort(
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_size(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	int result               = 0;
	int size_is_set          = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_size(
	          file,
	          &size,
	          &error );

	MSIECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size_is_set = result;

	/* Test error cases
	 */
	result = libmsiecf_file_get_size(
	          NULL,
	          &size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( size_is_set != 0 )
	{
		result = libmsiecf_file_get_size(
		          file,
		          NULL,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_ascii_codepage(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error  = NULL;
	int ascii_codepage        = 0;
	int ascii_codepage_is_set = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_ascii_codepage(
	          file,
	          &ascii_codepage,
	          &error );

	MSIECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ascii_codepage_is_set = result;

	/* Test error cases
	 */
	result = libmsiecf_file_get_ascii_codepage(
	          NULL,
	          &ascii_codepage,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( ascii_codepage_is_set != 0 )
	{
		result = libmsiecf_file_get_ascii_codepage(
		          file,
		          NULL,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_set_ascii_codepage(
     libmsiecf_file_t *file )
{
	int supported_codepages[ 15 ] = {
		LIBMSIECF_CODEPAGE_ASCII,
		LIBMSIECF_CODEPAGE_WINDOWS_874,
		LIBMSIECF_CODEPAGE_WINDOWS_932,
		LIBMSIECF_CODEPAGE_WINDOWS_936,
		LIBMSIECF_CODEPAGE_WINDOWS_949,
		LIBMSIECF_CODEPAGE_WINDOWS_950,
		LIBMSIECF_CODEPAGE_WINDOWS_1250,
		LIBMSIECF_CODEPAGE_WINDOWS_1251,
		LIBMSIECF_CODEPAGE_WINDOWS_1252,
		LIBMSIECF_CODEPAGE_WINDOWS_1253,
		LIBMSIECF_CODEPAGE_WINDOWS_1254,
		LIBMSIECF_CODEPAGE_WINDOWS_1255,
		LIBMSIECF_CODEPAGE_WINDOWS_1256,
		LIBMSIECF_CODEPAGE_WINDOWS_1257,
		LIBMSIECF_CODEPAGE_WINDOWS_1258 };

	int unsupported_codepages[ 17 ] = {
		LIBMSIECF_CODEPAGE_ISO_8859_1,
		LIBMSIECF_CODEPAGE_ISO_8859_2,
		LIBMSIECF_CODEPAGE_ISO_8859_3,
		LIBMSIECF_CODEPAGE_ISO_8859_4,
		LIBMSIECF_CODEPAGE_ISO_8859_5,
		LIBMSIECF_CODEPAGE_ISO_8859_6,
		LIBMSIECF_CODEPAGE_ISO_8859_7,
		LIBMSIECF_CODEPAGE_ISO_8859_8,
		LIBMSIECF_CODEPAGE_ISO_8859_9,
		LIBMSIECF_CODEPAGE_ISO_8859_10,
		LIBMSIECF_CODEPAGE_ISO_8859_11,
		LIBMSIECF_CODEPAGE_ISO_8859_13,
		LIBMSIECF_CODEPAGE_ISO_8859_14,
		LIBMSIECF_CODEPAGE_ISO_8859_15,
		LIBMSIECF_CODEPAGE_ISO_8859_16,
		LIBMSIECF_CODEPAGE_KOI8_R,
		LIBMSIECF_CODEPAGE_KOI8_U };

	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int index                = 0;
	int result               = 0;

	/* Test set ASCII codepage
	 */
	for( index = 0;
	     index < 15;
	     index++ )
	{
		codepage = supported_codepages[ index ];

		result = libmsiecf_file_set_ascii_codepage(
		          file,
		          codepage,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        MSIECF_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
	/* Test error cases
	 */
	result = libmsiecf_file_set_ascii_codepage(
	          NULL,
	          LIBMSIECF_CODEPAGE_ASCII,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	for( index = 0;
	     index < 17;
	     index++ )
	{
		codepage = unsupported_codepages[ index ];

		result = libmsiecf_file_set_ascii_codepage(
		          file,
		          codepage,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

	        MSIECF_TEST_ASSERT_IS_NOT_NULL(
	         "error",
	         error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libmsiecf_file_set_ascii_codepage(
	          file,
	          LIBMSIECF_CODEPAGE_WINDOWS_1252,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_number_of_unallocated_blocks function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_number_of_unallocated_blocks(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error                = NULL;
	int number_of_unallocated_blocks        = 0;
	int number_of_unallocated_blocks_is_set = 0;
	int result                              = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_number_of_unallocated_blocks(
	          file,
	          &number_of_unallocated_blocks,
	          &error );

	MSIECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_unallocated_blocks_is_set = result;

	/* Test error cases
	 */
	result = libmsiecf_file_get_number_of_unallocated_blocks(
	          NULL,
	          &number_of_unallocated_blocks,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( number_of_unallocated_blocks_is_set != 0 )
	{
		result = libmsiecf_file_get_number_of_unallocated_blocks(
		          file,
		          NULL,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_number_of_cache_directories function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_number_of_cache_directories(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error               = NULL;
	int number_of_cache_directories        = 0;
	int number_of_cache_directories_is_set = 0;
	int result                             = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_number_of_cache_directories(
	          file,
	          &number_of_cache_directories,
	          &error );

	MSIECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_cache_directories_is_set = result;

	/* Test error cases
	 */
	result = libmsiecf_file_get_number_of_cache_directories(
	          NULL,
	          &number_of_cache_directories,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( number_of_cache_directories_is_set != 0 )
	{
		result = libmsiecf_file_get_number_of_cache_directories(
		          file,
		          NULL,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_number_of_items function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_number_of_items(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error   = NULL;
	int number_of_items        = 0;
	int number_of_items_is_set = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_number_of_items(
	          file,
	          &number_of_items,
	          &error );

	MSIECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_items_is_set = result;

	/* Test error cases
	 */
	result = libmsiecf_file_get_number_of_items(
	          NULL,
	          &number_of_items,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( number_of_items_is_set != 0 )
	{
		result = libmsiecf_file_get_number_of_items(
		          file,
		          NULL,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_number_of_recovered_items function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_number_of_recovered_items(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error             = NULL;
	int number_of_recovered_items        = 0;
	int number_of_recovered_items_is_set = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_number_of_recovered_items(
	          file,
	          &number_of_recovered_items,
	          &error );

	MSIECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_recovered_items_is_set = result;

	/* Test error cases
	 */
	result = libmsiecf_file_get_number_of_recovered_items(
	          NULL,
	          &number_of_recovered_items,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( number_of_recovered_items_is_set != 0 )
	{
		result = libmsiecf_file_get_number_of_recovered_items(
		          file,
		          NULL,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

/* Tests the libmsiecf_internal_file_open_read function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_open_read(
     void )
{
	uint8_t data[ 0x5000 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmsiecf_file_t *file           = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = msiecf_test_file_build_synthetic_data(
	          data,
	          0x5000 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          0x5000,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libmsiecf_internal_file_open_read(
	          (libmsiecf_internal_file_t *) file,
	          file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_internal_file_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Already opened (file_header != NULL)
	 */
	result = libmsiecf_internal_file_open_read(
	          (libmsiecf_internal_file_t *) file,
	          file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	( (libmsiecf_internal_file_t *) file )->file_io_handle = file_io_handle;

	result = libmsiecf_file_close(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = msiecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

/* Tests the libmsiecf_file_get_format_version function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_format_version(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint8_t major_version    = 0;
	uint8_t minor_version    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_format_version(
	          file,
	          &major_version,
	          &minor_version,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_file_get_format_version(
	          NULL,
	          &major_version,
	          &minor_version,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_format_version(
	          file,
	          NULL,
	          &minor_version,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_format_version(
	          file,
	          &major_version,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_unallocated_block function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_unallocated_block(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error         = NULL;
	size64_t size                    = 0;
	off64_t offset                   = 0;
	int number_of_unallocated_blocks = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_number_of_unallocated_blocks(
	          file,
	          &number_of_unallocated_blocks,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( number_of_unallocated_blocks > 0 )
	{
		result = libmsiecf_file_get_unallocated_block(
		          file,
		          0,
		          &offset,
		          &size,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libmsiecf_file_get_unallocated_block(
	          NULL,
	          0,
	          &offset,
	          &size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_unallocated_block(
	          file,
	          -1,
	          &offset,
	          &size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( number_of_unallocated_blocks > 0 )
	{
		result = libmsiecf_file_get_unallocated_block(
		          file,
		          0,
		          NULL,
		          &size,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libmsiecf_file_get_unallocated_block(
		          file,
		          0,
		          &offset,
		          NULL,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_cache_directory_name function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_cache_directory_name(
     libmsiecf_file_t *file )
{
	char string[ 16 ];

	libcerror_error_t *error        = NULL;
	int number_of_cache_directories = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_number_of_cache_directories(
	          file,
	          &number_of_cache_directories,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( number_of_cache_directories > 0 )
	{
		result = libmsiecf_file_get_cache_directory_name(
		          file,
		          0,
		          string,
		          16,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libmsiecf_file_get_cache_directory_name(
	          NULL,
	          0,
	          string,
	          16,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_cache_directory_name(
	          file,
	          -1,
	          string,
	          16,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_cache_directory_name(
	          file,
	          0,
	          NULL,
	          16,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_cache_directory_name(
	          file,
	          0,
	          string,
	          8,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_item_by_index function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_item_by_index(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error = NULL;
	libmsiecf_item_t *item   = NULL;
	int number_of_items      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_number_of_items(
	          file,
	          &number_of_items,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( number_of_items > 0 )
	{
		result = libmsiecf_file_get_item_by_index(
		          file,
		          0,
		          &item,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "item",
		 item );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test item already set
		 */
		result = libmsiecf_file_get_item_by_index(
		          file,
		          0,
		          &item,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libmsiecf_item_free(
		          &item,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "item",
		 item );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libmsiecf_file_get_item_by_index(
	          NULL,
	          0,
	          &item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_item_by_index(
	          file,
	          -1,
	          &item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_item_by_index(
	          file,
	          0,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item != NULL )
	{
		libmsiecf_item_free(
		 &item,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmsiecf_file_get_recovered_item_by_index function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_get_recovered_item_by_index(
     libmsiecf_file_t *file )
{
	libcerror_error_t *error         = NULL;
	libmsiecf_item_t *recovered_item = NULL;
	int number_of_recovered_items    = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libmsiecf_file_get_number_of_recovered_items(
	          file,
	          &number_of_recovered_items,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( number_of_recovered_items > 0 )
	{
		result = libmsiecf_file_get_recovered_item_by_index(
		          file,
		          0,
		          &recovered_item,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "recovered_item",
		 recovered_item );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test recovered item already set
		 */
		result = libmsiecf_file_get_recovered_item_by_index(
		          file,
		          0,
		          &recovered_item,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libmsiecf_item_free(
		          &recovered_item,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "recovered_item",
		 recovered_item );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libmsiecf_file_get_recovered_item_by_index(
	          NULL,
	          0,
	          &recovered_item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_recovered_item_by_index(
	          file,
	          -1,
	          &recovered_item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_recovered_item_by_index(
	          file,
	          0,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( recovered_item != NULL )
	{
		libmsiecf_item_free(
		 &recovered_item,
		 NULL );
	}
	return( 0 );
}

/* Tests the file getters on a synthetic file with unallocated blocks and recovered items
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_synthetic(
     void )
{
	uint8_t data[ 0x5000 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmsiecf_file_t *file           = NULL;
	int result                       = 0;

	result = msiecf_test_file_build_synthetic_data(
	          data,
	          0x5000 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          0x5000,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "msiecf_test_file_get_format_version",
	 msiecf_test_file_get_format_version(
	  file ),
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "msiecf_test_file_get_unallocated_block",
	 msiecf_test_file_get_unallocated_block(
	  file ),
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "msiecf_test_file_get_cache_directory_name",
	 msiecf_test_file_get_cache_directory_name(
	  file ),
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "msiecf_test_file_get_item_by_index",
	 msiecf_test_file_get_item_by_index(
	  file ),
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "msiecf_test_file_get_recovered_item_by_index",
	 msiecf_test_file_get_recovered_item_by_index(
	  file ),
	 1 );

	result = libmsiecf_file_close(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = msiecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_MSIECF_TEST_MEMORY ) || defined( HAVE_MSIECF_TEST_RWLOCK )

/* Retrieves the counters of the memory functions that can be made to fail
 * Returns the number of counters
 */
int msiecf_test_file_get_memory_fault_counters(
     int **fault_counters )
{
	int number_of_faults = 0;

#if defined( HAVE_MSIECF_TEST_MEMORY )
	fault_counters[ number_of_faults++ ] = &msiecf_test_malloc_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &msiecf_test_memset_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &msiecf_test_realloc_attempts_before_fail;

#if defined( OPTIMIZATION_DISABLED )
	/* A failing memcpy is only detected if it is not replaced by a compiler built-in
	 */
	fault_counters[ number_of_faults++ ] = &msiecf_test_memcpy_attempts_before_fail;
#endif
#else
	MSIECF_TEST_UNREFERENCED_PARAMETER( fault_counters )
#endif
	return( number_of_faults );
}

/* Tests opening a synthetic file with failing memory and lock functions
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_open_faults(
     void )
{
	uint8_t data[ 0x5000 ];

	int *fault_counters[ 8 ];

	const char *filename             = "msiecf_test_file_faults.tmp";
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmsiecf_file_t *file           = NULL;
	FILE *stream                     = NULL;
	int *fault_counter               = NULL;
	size64_t size                    = 0;
	size_t write_count               = 0;
	int fault_index                  = 0;
	int fault_was_used               = 0;
	int number_of_faults             = 0;
	int open_index                   = 0;
	int result                       = 0;
	int test_number                  = 0;

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	const wchar_t *wide_filename     = L"msiecf_test_file_faults.tmp";
	int number_of_open_functions     = 3;
#else
	int number_of_open_functions     = 2;
#endif

	/* Initialize test
	 */
	result = msiecf_test_file_build_synthetic_data(
	          data,
	          0x5000 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stream = file_stream_open(
	          filename,
	          FILE_STREAM_BINARY_OPEN_WRITE );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	write_count = file_stream_write(
	               stream,
	               data,
	               0x5000 );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 0x5000 );

	result = file_stream_close(
	          stream );

	stream = NULL;

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          0x5000,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	number_of_faults = msiecf_test_file_get_memory_fault_counters(
	                    fault_counters );

#if defined( HAVE_MSIECF_TEST_RWLOCK )
	fault_counters[ number_of_faults++ ] = &msiecf_test_pthread_rwlock_init_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &msiecf_test_pthread_rwlock_rdlock_attempts_before_fail;
#endif

	/* Test error cases
	 * open_index 0: file IO handle, 1: narrow filename, 2: wide filename
	 */
	for( open_index = 0;
	     open_index < number_of_open_functions;
	     open_index++ )
	{
		for( fault_index = 0;
		     fault_index < number_of_faults;
		     fault_index++ )
		{
			fault_counter = fault_counters[ fault_index ];

			for( test_number = 0;
			     test_number < 1024;
			     test_number++ )
			{
				result = libmsiecf_file_initialize(
				          &file,
				          &error );

				MSIECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*fault_counter = test_number;

				if( open_index == 0 )
				{
					result = libmsiecf_file_open_file_io_handle(
					          file,
					          file_io_handle,
					          LIBMSIECF_OPEN_READ,
					          &error );
				}
				else if( open_index == 1 )
				{
					result = libmsiecf_file_open(
					          file,
					          filename,
					          LIBMSIECF_OPEN_READ,
					          &error );
				}
#if defined( HAVE_WIDE_CHARACTER_TYPE )
				else
				{
					result = libmsiecf_file_open_wide(
					          file,
					          wide_filename,
					          LIBMSIECF_OPEN_READ,
					          &error );
				}
#endif
				fault_was_used = ( *fault_counter == -1 );

				*fault_counter = -1;

				if( fault_was_used != 0 )
				{
					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					MSIECF_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				else
				{
					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					result = libmsiecf_file_get_size(
					          file,
					          &size,
					          &error );

					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					MSIECF_TEST_ASSERT_EQUAL_UINT64(
					 "size",
					 (uint64_t) size,
					 (uint64_t) 0x5000 );
				}
				result = libmsiecf_file_free(
				          &file,
				          &error );

				MSIECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( fault_was_used == 0 )
				{
					break;
				}
			}
			MSIECF_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 1024 );
		}
	}
	/* Clean up
	 */
	result = msiecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 filename );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	remove(
	 filename );

	return( 0 );
}

/* Tests closing and freeing a file with failing memory and lock functions
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_close_faults(
     void )
{
	uint8_t data[ 0x5000 ];

	int *fault_counters[ 8 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmsiecf_file_t *file           = NULL;
	int *fault_counter               = NULL;
	int fault_index                  = 0;
	int fault_was_used               = 0;
	int free_index                   = 0;
	int number_of_faults             = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	result = msiecf_test_file_build_synthetic_data(
	          data,
	          0x5000 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 * free_index 0: libmsiecf_file_close, 1: libmsiecf_file_free of an open file
	 */
	for( free_index = 0;
	     free_index < 2;
	     free_index++ )
	{
		number_of_faults = msiecf_test_file_get_memory_fault_counters(
		                    fault_counters );

#if defined( HAVE_MSIECF_TEST_RWLOCK )
		fault_counters[ number_of_faults++ ] = &msiecf_test_pthread_rwlock_destroy_attempts_before_fail;
		fault_counters[ number_of_faults++ ] = &msiecf_test_pthread_rwlock_rdlock_attempts_before_fail;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
		fault_counters[ number_of_faults++ ] = &msiecf_test_pthread_rwlock_unlock_attempts_before_fail;
#endif
		if( free_index == 0 )
		{
			fault_counters[ number_of_faults++ ] = &msiecf_test_pthread_rwlock_wrlock_attempts_before_fail;
		}
#endif

		for( fault_index = 0;
		     fault_index < number_of_faults;
		     fault_index++ )
		{
			fault_counter = fault_counters[ fault_index ];

			for( test_number = 0;
			     test_number < 1024;
			     test_number++ )
			{
				result = libmsiecf_file_initialize(
				          &file,
				          &error );

				MSIECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = msiecf_test_open_file_io_handle(
				          &file_io_handle,
				          data,
				          0x5000,
				          &error );

				MSIECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libmsiecf_file_open_file_io_handle(
				          file,
				          file_io_handle,
				          LIBMSIECF_OPEN_READ,
				          &error );

				MSIECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*fault_counter = test_number;

				if( free_index == 0 )
				{
					result = libmsiecf_file_close(
					          file,
					          &error );
				}
				else
				{
					result = libmsiecf_file_free(
					          &file,
					          &error );
				}
				fault_was_used = ( *fault_counter == -1 );

				*fault_counter = -1;

				if( fault_was_used != 0 )
				{
					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					MSIECF_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				else
				{
					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 free_index );
				}
				if( file != NULL )
				{
					result = libmsiecf_file_free(
					          &file,
					          &error );

					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				result = msiecf_test_close_file_io_handle(
				          &file_io_handle,
				          &error );

				MSIECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				if( fault_was_used == 0 )
				{
					break;
				}
			}
			MSIECF_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 1024 );
		}
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) || defined( HAVE_MSIECF_TEST_RWLOCK ) */

/* Tests the file functions on errors, using synthetic data
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_errors(
     void )
{
	uint8_t data[ 0x5000 ];
	char name[ 9 ];

	msiecf_test_faulty_io_handle_t faulty_io_handle;

	size_t truncated_sizes[ 7 ] = {
		0x20, 0x49, 0x100, 0x251, 0x4000, 0x4084, 0x4800 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmsiecf_file_t *file           = NULL;
	libmsiecf_item_t *item           = NULL;
	off64_t block_offset             = 0;
	size64_t block_size              = 0;
	size64_t size                    = 0;
	uint8_t major_version            = 0;
	uint8_t minor_version            = 0;
	int number_of_elements           = 0;
	int result                       = 0;
	int size_index                   = 0;

#if defined( HAVE_MSIECF_TEST_RWLOCK ) || defined( HAVE_MSIECF_TEST_MEMORY )
	int *fault_counters[ 8 ];

	int *fault_counter               = NULL;
	int fault_index                  = 0;
	int fault_was_used               = 0;
	int ascii_codepage               = 0;
	int function_index               = 0;
	int number_of_faults             = 0;
	int test_number                  = 0;
#endif

	/* Initialize test
	 */
	result = msiecf_test_file_build_synthetic_data(
	          data,
	          0x5000 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          0x5000,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: file is not open
	 */
	result = libmsiecf_file_get_size(
	          file,
	          &size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_format_version(
	          file,
	          &major_version,
	          &minor_version,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_unallocated_block(
	          file,
	          0,
	          &block_offset,
	          &block_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_cache_directory_name(
	          file,
	          0,
	          name,
	          9,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_number_of_items(
	          file,
	          &number_of_elements,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_item_by_index(
	          file,
	          0,
	          &item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_recovered_item_by_index(
	          file,
	          0,
	          &item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_close(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases: invalid open arguments
	 */
	result = libmsiecf_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open(
	          file,
	          "test",
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libmsiecf_file_open_wide(
	          file,
	          L"test",
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_ACCESS_FLAG_READ | LIBMSIECF_ACCESS_FLAG_WRITE,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open(
	          file,
	          "test",
	          LIBMSIECF_ACCESS_FLAG_READ | LIBMSIECF_ACCESS_FLAG_WRITE,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libmsiecf_file_open_wide(
	          file,
	          L"test",
	          LIBMSIECF_ACCESS_FLAG_READ | LIBMSIECF_ACCESS_FLAG_WRITE,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif

	result = libmsiecf_file_open(
	          NULL,
	          "test",
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open(
	          file,
	          NULL,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libmsiecf_file_open_wide(
	          NULL,
	          L"test",
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_open_wide(
	          file,
	          NULL,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error case: file IO handle is already set
	 */
	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_MSIECF_TEST_RWLOCK ) || defined( HAVE_MSIECF_TEST_MEMORY )

	/* Test error cases: every memory and lock function call of a getter fails once
	 */
	number_of_faults = msiecf_test_file_get_memory_fault_counters(
	                    fault_counters );

#if defined( HAVE_MSIECF_TEST_RWLOCK )
	fault_counters[ number_of_faults++ ] = &msiecf_test_pthread_rwlock_rdlock_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &msiecf_test_pthread_rwlock_wrlock_attempts_before_fail;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	fault_counters[ number_of_faults++ ] = &msiecf_test_pthread_rwlock_unlock_attempts_before_fail;
#endif
#endif

	for( function_index = 0;
	     function_index < 12;
	     function_index++ )
	{
		for( fault_index = 0;
		     fault_index < number_of_faults;
		     fault_index++ )
		{
			fault_counter = fault_counters[ fault_index ];

			for( test_number = 0;
			     test_number < 256;
			     test_number++ )
			{
				*fault_counter = test_number;

				switch( function_index )
				{
					case 0:
						result = libmsiecf_file_get_size(
						          file,
						          &size,
						          &error );
						break;

					case 1:
						result = libmsiecf_file_get_ascii_codepage(
						          file,
						          &ascii_codepage,
						          &error );
						break;

					case 2:
						result = libmsiecf_file_set_ascii_codepage(
						          file,
						          LIBMSIECF_CODEPAGE_WINDOWS_1250,
						          &error );
						break;

					case 3:
						result = libmsiecf_file_get_format_version(
						          file,
						          &major_version,
						          &minor_version,
						          &error );
						break;

					case 4:
						result = libmsiecf_file_get_number_of_unallocated_blocks(
						          file,
						          &number_of_elements,
						          &error );
						break;

					case 5:
						result = libmsiecf_file_get_unallocated_block(
						          file,
						          0,
						          &block_offset,
						          &block_size,
						          &error );
						break;

					case 6:
						result = libmsiecf_file_get_number_of_cache_directories(
						          file,
						          &number_of_elements,
						          &error );
						break;

					case 7:
						result = libmsiecf_file_get_cache_directory_name(
						          file,
						          0,
						          name,
						          9,
						          &error );
						break;

					case 8:
						result = libmsiecf_file_get_number_of_items(
						          file,
						          &number_of_elements,
						          &error );
						break;

					case 9:
						result = libmsiecf_file_get_item_by_index(
						          file,
						          0,
						          &item,
						          &error );
						break;

					case 10:
						result = libmsiecf_file_get_number_of_recovered_items(
						          file,
						          &number_of_elements,
						          &error );
						break;

					case 11:
						result = libmsiecf_file_get_recovered_item_by_index(
						          file,
						          0,
						          &item,
						          &error );
						break;
				}
				fault_was_used = ( *fault_counter == -1 );

				*fault_counter = -1;

				if( fault_was_used != 0 )
				{
					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					MSIECF_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				else
				{
					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				/* The item is also set if releasing the lock fails
				 */
				if( item != NULL )
				{
					result = libmsiecf_item_free(
					          &item,
					          &error );

					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( fault_was_used == 0 )
				{
					break;
				}
			}
			MSIECF_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 256 );
		}
	}
#endif /* defined( HAVE_MSIECF_TEST_RWLOCK ) || defined( HAVE_MSIECF_TEST_MEMORY ) */

	result = libmsiecf_file_close(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = msiecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error case: file IO handle without an is open function
	 */
	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) data,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: file IO handle functions fail
	 */
	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &faulty_io_handle,
	  0,
	  sizeof( msiecf_test_faulty_io_handle_t ) ) );

	faulty_io_handle.data      = data;
	faulty_io_handle.data_size = 0x5000;

	result = msiecf_test_faulty_file_io_handle_initialize(
	          &file_io_handle,
	          &faulty_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	faulty_io_handle.is_open = -1;

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	faulty_io_handle.is_open    = 0;
	faulty_io_handle.open_fails = 1;

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	faulty_io_handle.open_fails  = 0;
	faulty_io_handle.close_fails = 1;

	result = libmsiecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_close(
	          file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: truncated data
	 */
	for( size_index = 0;
	     size_index < 7;
	     size_index++ )
	{
		result = msiecf_test_open_file_io_handle(
		          &file_io_handle,
		          data,
		          truncated_sizes[ size_index ],
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libmsiecf_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBMSIECF_OPEN_READ,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libmsiecf_file_get_size(
		          file,
		          &size,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = msiecf_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	/* Clean up
	 */
	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item != NULL )
	{
		libmsiecf_item_free(
		 &item,
		 NULL );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

/* Tests the internal file functions on a file with missing or already set values
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_internal_errors(
     void )
{
	libmsiecf_internal_file_t internal_file;

	libcerror_error_t *error = NULL;
	int result               = 0;
	int value_index          = 0;

	/* Initialize test
	 */
	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &internal_file,
	  0,
	  sizeof( libmsiecf_internal_file_t ) ) );

	/* Test error cases: missing IO handle
	 */
	result = libmsiecf_file_signal_abort(
	          (libmsiecf_file_t *) &internal_file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_get_ascii_codepage(
	          (libmsiecf_file_t *) &internal_file,
	          &value_index,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_file_set_ascii_codepage(
	          (libmsiecf_file_t *) &internal_file,
	          LIBMSIECF_CODEPAGE_ASCII,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_internal_file_open_read(
	          &internal_file,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases: value already set
	 */
	for( value_index = 0;
	     value_index < 5;
	     value_index++ )
	{
		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "memset",
		 memory_set(
		  &internal_file,
		  0,
		  sizeof( libmsiecf_internal_file_t ) ) );

		/* The values are only checked for being set and are not dereferenced
		 */
		internal_file.io_handle = (libmsiecf_io_handle_t *) &internal_file;

		switch( value_index )
		{
			case 0:
				internal_file.file_header = (libmsiecf_file_header_t *) &internal_file;
				break;

			case 1:
				internal_file.cache_directory_table = (libmsiecf_cache_directory_table_t *) &internal_file;
				break;

			case 2:
				internal_file.item_array = (libcdata_array_t *) &internal_file;
				break;

			case 3:
				internal_file.recovered_item_array = (libcdata_array_t *) &internal_file;
				break;

			default:
				internal_file.unallocated_block_list = (libcdata_range_list_t *) &internal_file;
				break;
		}
		result = libmsiecf_internal_file_open_read(
		          &internal_file,
		          NULL,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

#if defined( HAVE_MSIECF_TEST_LIBC )

/* Tests the libmsiecf_file_close function with close failing
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_file_close_descriptor_failure(
     void )
{
	uint8_t data[ 0x5000 ];

	libcerror_error_t *error = NULL;
	libmsiecf_file_t *file   = NULL;
	FILE *stream             = NULL;
	size_t write_count       = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = msiecf_test_file_build_synthetic_data(
	          data,
	          0x5000 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stream = file_stream_open(
	          "msiecf_test_file_close.tmp",
	          FILE_STREAM_BINARY_OPEN_WRITE );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	write_count = file_stream_write(
	               stream,
	               data,
	               0x5000 );

	file_stream_close(
	 stream );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 0x5000 );

	result = libmsiecf_file_initialize(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_file_open(
	          file,
	          "msiecf_test_file_close.tmp",
	          LIBMSIECF_OPEN_READ,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: the file descriptor cannot be closed
	 */
	msiecf_test_close_attempts_before_fail = 0;

	result = libmsiecf_file_close(
	          file,
	          &error );

	msiecf_test_close_attempts_before_fail = -1;

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmsiecf_file_free(
	          &file,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "msiecf_test_file_close.tmp" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libmsiecf_file_free(
		 &file,
		 NULL );
	}
	remove(
	 "msiecf_test_file_close.tmp" );

	return( 0 );
}

#endif /* defined( HAVE_MSIECF_TEST_LIBC ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libcerror_error_t *error   = NULL;
	libmsiecf_file_t *file     = NULL;
	system_character_t *source = NULL;
	system_integer_t option    = 0;
	int result                 = 0;

	while( ( option = msiecf_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( MSIECF_TEST_FILE_VERBOSE )
	libmsiecf_notify_set_verbose(
	 1 );
	libmsiecf_notify_set_stream(
	 stderr,
	 NULL );
#endif

	MSIECF_TEST_RUN(
	 "libmsiecf_file_initialize",
	 msiecf_test_file_initialize );

	MSIECF_TEST_RUN(
	 "libmsiecf_file_free",
	 msiecf_test_file_free );

	MSIECF_TEST_RUN(
	 "libmsiecf_file_errors",
	 msiecf_test_file_errors );

#if defined( HAVE_MSIECF_TEST_MEMORY ) || defined( HAVE_MSIECF_TEST_RWLOCK )

	MSIECF_TEST_RUN(
	 "libmsiecf_file_open_faults",
	 msiecf_test_file_open_faults );

	MSIECF_TEST_RUN(
	 "libmsiecf_file_close_faults",
	 msiecf_test_file_close_faults );

#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) || defined( HAVE_MSIECF_TEST_RWLOCK ) */

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

	MSIECF_TEST_RUN(
	 "libmsiecf_internal_file_errors",
	 msiecf_test_file_internal_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

#if defined( HAVE_MSIECF_TEST_LIBC )

	MSIECF_TEST_RUN(
	 "libmsiecf_file_close_descriptor_failure",
	 msiecf_test_file_close_descriptor_failure );

#endif /* defined( HAVE_MSIECF_TEST_LIBC ) */

	MSIECF_TEST_RUN(
	 "libmsiecf_file_synthetic",
	 msiecf_test_file_synthetic );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_open",
		 msiecf_test_file_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_open_wide",
		 msiecf_test_file_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#if defined( LIBMSIECF_HAVE_BFIO )

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_open_file_io_handle",
		 msiecf_test_file_open_file_io_handle,
		 source );

#endif /* defined( LIBMSIECF_HAVE_BFIO ) */

		MSIECF_TEST_RUN(
		 "libmsiecf_file_close",
		 msiecf_test_file_close );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_open_close",
		 msiecf_test_file_open_close,
		 source );

		/* Initialize test
		 */
		result = msiecf_test_file_open_source(
		          &file,
		          source,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_signal_abort",
		 msiecf_test_file_signal_abort,
		 file );

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

		MSIECF_TEST_RUN(
		 "libmsiecf_internal_file_open_read",
		 msiecf_test_file_open_read );

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_size",
		 msiecf_test_file_get_size,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_ascii_codepage",
		 msiecf_test_file_get_ascii_codepage,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_set_ascii_codepage",
		 msiecf_test_file_set_ascii_codepage,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_format_version",
		 msiecf_test_file_get_format_version,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_number_of_unallocated_blocks",
		 msiecf_test_file_get_number_of_unallocated_blocks,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_unallocated_block",
		 msiecf_test_file_get_unallocated_block,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_number_of_cache_directories",
		 msiecf_test_file_get_number_of_cache_directories,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_cache_directory_name",
		 msiecf_test_file_get_cache_directory_name,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_number_of_items",
		 msiecf_test_file_get_number_of_items,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_item_by_index",
		 msiecf_test_file_get_item_by_index,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_number_of_recovered_items",
		 msiecf_test_file_get_number_of_recovered_items,
		 file );

		MSIECF_TEST_RUN_WITH_ARGS(
		 "libmsiecf_file_get_recovered_item_by_index",
		 msiecf_test_file_get_recovered_item_by_index,
		 file );

		/* Clean up
		 */
		result = msiecf_test_file_close_source(
		          &file,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		msiecf_test_file_close_source(
		 &file,
		 NULL );
	}
	return( EXIT_FAILURE );
}

