/*
 * Library support functions test program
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
#include "msiecf_test_libcerror.h"
#include "msiecf_test_libmsiecf.h"
#include "msiecf_test_macros.h"
#include "msiecf_test_memory.h"
#include "msiecf_test_unused.h"

#if !defined( LIBMSIECF_HAVE_BFIO )

LIBMSIECF_EXTERN \
int libmsiecf_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

#endif /* !defined( LIBMSIECF_HAVE_BFIO ) */

/* Tests the libmsiecf_get_version function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	version_string = libmsiecf_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBMSIECF_VERSION_STRING,
	          9 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libmsiecf_get_access_flags_read function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_get_access_flags_read(
     void )
{
	int access_flags = 0;

	access_flags = libmsiecf_get_access_flags_read();

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBMSIECF_ACCESS_FLAG_READ );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libmsiecf_get_codepage function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_get_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int result               = 0;

	result = libmsiecf_get_codepage(
	          &codepage,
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
	result = libmsiecf_get_codepage(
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

/* Tests the libmsiecf_set_codepage function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_set_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libmsiecf_set_codepage(
	          0,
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
	result = libmsiecf_set_codepage(
	          -1,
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

/* Tests the libmsiecf_check_file_signature function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_check_file_signature(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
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

		/* Test check file signature
		 */
		result = libmsiecf_check_file_signature(
		          narrow_source,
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
	result = libmsiecf_check_file_signature(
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

	result = libmsiecf_check_file_signature(
	          "",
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

	if( source != NULL )
	{
#if defined( HAVE_MSIECF_TEST_MEMORY )

		/* Test libmsiecf_check_file_signature with malloc failing in libbfio_file_initialize
		 */
		msiecf_test_malloc_attempts_before_fail = 0;

		result = libmsiecf_check_file_signature(
		          narrow_source,
		          &error );

		if( msiecf_test_malloc_attempts_before_fail != -1 )
		{
			msiecf_test_malloc_attempts_before_fail = -1;
		}
		else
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
#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) */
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libmsiecf_check_file_signature_wide function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_check_file_signature_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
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

		/* Test check file signature
		 */
		result = libmsiecf_check_file_signature_wide(
		          wide_source,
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
	result = libmsiecf_check_file_signature_wide(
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

	result = libmsiecf_check_file_signature_wide(
	          L"",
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

	if( source != NULL )
	{
#if defined( HAVE_MSIECF_TEST_MEMORY )

		/* Test libmsiecf_check_file_signature_wide with malloc failing in libbfio_file_initialize
		 */
		msiecf_test_malloc_attempts_before_fail = 0;

		result = libmsiecf_check_file_signature_wide(
		          wide_source,
		          &error );

		if( msiecf_test_malloc_attempts_before_fail != -1 )
		{
			msiecf_test_malloc_attempts_before_fail = -1;
		}
		else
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
#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) */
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

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libmsiecf_check_file_signature_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_check_file_signature_file_io_handle(
     const system_character_t *source )
{
	uint8_t empty_block[ 8192 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 sizeof( uint8_t ) * 8192 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	if( source != NULL )
	{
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

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check file signature
		 */
		result = libmsiecf_check_file_signature_file_io_handle(
		          file_io_handle,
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
	result = libmsiecf_check_file_signature_file_io_handle(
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

	/* Clean up
	 */
	if( source != NULL )
	{
		result = libbfio_handle_close(
		          file_io_handle,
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

		MSIECF_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test check file signature with data too small
	 */
	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 1,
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

	result = libmsiecf_check_file_signature_file_io_handle(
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

	result = msiecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with empty block
	 */
	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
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

	result = libmsiecf_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = msiecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	return( 0 );
}

/* Tests the libmsiecf_check_file_signature functions with failing file IO functions
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_check_file_signature_errors(
     void )
{
	uint8_t data[ 32 ] = {
		'C', 'l', 'i', 'e', 'n', 't', ' ', 'U', 'r', 'l', 'C', 'a', 'c', 'h', 'e', ' ',
		'M', 'M', 'F', ' ', 'V', 'e', 'r', ' ', '5', '.', '2', 0, 0, 0, 0, 0 };

	msiecf_test_faulty_io_handle_t faulty_io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

#if defined( HAVE_MSIECF_TEST_MEMORY )
	const char *filename             = "msiecf_test_support.tmp";
	FILE *stream                     = NULL;
	size_t write_count               = 0;
	int fault_was_used               = 0;
	int function_index               = 0;
	int test_number                  = 0;

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	int number_of_functions          = 2;
#else
	int number_of_functions          = 1;
#endif
#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) */

	/* Initialize test
	 */
	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &faulty_io_handle,
	  0,
	  sizeof( msiecf_test_faulty_io_handle_t ) ) );

	faulty_io_handle.data      = data;
	faulty_io_handle.data_size = 32;

	result = msiecf_test_faulty_file_io_handle_initialize(
	          &file_io_handle,
	          &faulty_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libmsiecf_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	faulty_io_handle.is_open = -1;

	result = libmsiecf_check_file_signature_file_io_handle(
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

	faulty_io_handle.is_open    = 0;
	faulty_io_handle.open_fails = 1;

	result = libmsiecf_check_file_signature_file_io_handle(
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

	faulty_io_handle.open_fails  = 0;
	faulty_io_handle.close_fails = 1;

	result = libmsiecf_check_file_signature_file_io_handle(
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

	/* A file IO handle that was opened in the function is closed after a read error
	 */
	faulty_io_handle.close_fails = 0;
	faulty_io_handle.data_size   = 8;

	result = libmsiecf_check_file_signature_file_io_handle(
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

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "faulty_io_handle.is_open",
	 faulty_io_handle.is_open,
	 0 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error case: the file does not exist
	 */
	result = libmsiecf_check_file_signature(
	          "msiecf_test_support_nonexistent.tmp",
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

	result = libmsiecf_check_file_signature_wide(
	          L"msiecf_test_support_nonexistent.tmp",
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

#if defined( HAVE_MSIECF_TEST_MEMORY )

	/* Test error cases: every memory allocation fails once
	 * function_index 0: narrow filename, 1: wide filename
	 */
	stream = file_stream_open(
	          filename,
	          FILE_STREAM_BINARY_OPEN_WRITE );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	write_count = file_stream_write(
	               stream,
	               data,
	               32 );

	file_stream_close(
	 stream );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 32 );

	for( function_index = 0;
	     function_index < number_of_functions;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 128;
		     test_number++ )
		{
			msiecf_test_malloc_attempts_before_fail = test_number;

			if( function_index == 0 )
			{
				result = libmsiecf_check_file_signature(
				          filename,
				          &error );
			}
#if defined( HAVE_WIDE_CHARACTER_TYPE )
			else
			{
				result = libmsiecf_check_file_signature_wide(
				          L"msiecf_test_support.tmp",
				          &error );
			}
#endif
			fault_was_used = ( msiecf_test_malloc_attempts_before_fail == -1 );

			msiecf_test_malloc_attempts_before_fail = -1;

			if( fault_was_used == 0 )
			{
				break;
			}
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
		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	remove(
	 filename );

#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) */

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
#if defined( HAVE_MSIECF_TEST_MEMORY )
	remove(
	 filename );
#endif
	return( 0 );
}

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
	system_character_t *source = NULL;
	system_integer_t option    = 0;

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
	MSIECF_TEST_RUN(
	 "libmsiecf_get_version",
	 msiecf_test_get_version );

	MSIECF_TEST_RUN(
	 "libmsiecf_get_access_flags_read",
	 msiecf_test_get_access_flags_read );

	MSIECF_TEST_RUN(
	 "libmsiecf_get_codepage",
	 msiecf_test_get_codepage );

	MSIECF_TEST_RUN(
	 "libmsiecf_set_codepage",
	 msiecf_test_set_codepage );

	MSIECF_TEST_RUN(
	 "libmsiecf_check_file_signature_errors",
	 msiecf_test_check_file_signature_errors );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_check_file_signature",
	 msiecf_test_check_file_signature,
	 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_check_file_signature_wide",
	 msiecf_test_check_file_signature_wide,
	 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_check_file_signature_file_io_handle",
	 msiecf_test_check_file_signature_file_io_handle,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

