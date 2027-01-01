/*
 * Library allocation_table type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "msiecf_test_functions.h"
#include "msiecf_test_libbfio.h"
#include "msiecf_test_libcdata.h"
#include "msiecf_test_libcerror.h"
#include "msiecf_test_libmsiecf.h"
#include "msiecf_test_macros.h"
#include "msiecf_test_memory.h"
#include "msiecf_test_unused.h"

#include "../libmsiecf/libmsiecf_allocation_table.h"
#include "../libmsiecf/libmsiecf_definitions.h"

uint8_t msiecf_test_allocation_table_data1[ 16 ] = {
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

/* Tests the libmsiecf_allocation_table_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_allocation_table_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle        = NULL;
	libcdata_range_list_t *allocation_table = NULL;
	libcerror_error_t *error                = NULL;
	int result                              = 0;

	/* Initialize test
	 */
	result = libcdata_range_list_initialize(
	          &allocation_table,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_table",
	 allocation_table );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize file IO handle
	 */
	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          msiecf_test_allocation_table_data1,
	          16,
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

	/* Test regular cases
	 */
	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          32768,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases with alternating allocated/unallocated blocks
	 */
	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          32768,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          0,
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
	result = libmsiecf_allocation_table_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          0,
	          32768,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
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

	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          NULL,
	          0,
	          32768,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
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

	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          -1,
	          32768,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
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

	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          (size64_t) INT32_MAX + 1,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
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

	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          32768,
	          -1,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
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

	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          32768,
	          65536,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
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

	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          32768,
	          0x4000,
	          0,
	          128,
	          58,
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

	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0x4000,
	          32768,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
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

	/* Test short read
	 */
	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          8,
	          32768,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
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

#if defined( HAVE_MSIECF_TEST_MEMORY )

	/* Test libmsiecf_allocation_table_read_file_io_handle with malloc failing
	 */
	msiecf_test_malloc_attempts_before_fail = 0;

	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          32768,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          58,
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

	/* Clean up file IO handle
	 */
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

	/* Test alternating unallocated/allocated blocks and offset >= file_size break
	 */
	msiecf_test_allocation_table_data1[ 0 ] = 0x55;

	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          msiecf_test_allocation_table_data1,
	          16,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          0x4200,
	          0x4000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          128,
	          4,
	          &error );

	msiecf_test_allocation_table_data1[ 0 ] = 0xff;

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	/* Clean up
	 */
	result = libcdata_range_list_free(
	          &allocation_table,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "allocation_table",
	 allocation_table );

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
	if( allocation_table != NULL )
	{
		libcdata_range_list_free(
		 &allocation_table,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmsiecf_allocation_table_read_file_io_handle function with limits and errors
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_allocation_table_limits(
     void )
{
	/* Blocks 0, 2 and 9 are allocated
	 */
	uint8_t data[ 2 ] = {
		0x05, 0x02 };

	libbfio_handle_t *file_io_handle        = NULL;
	libcdata_range_list_t *allocation_table = NULL;
	libcerror_error_t *error                = NULL;
	intptr_t *value                         = NULL;
	uint64_t range_offset                   = 0;
	uint64_t range_size                     = 0;
	int number_of_elements                  = 0;
	int result                              = 0;

#if defined( HAVE_MSIECF_TEST_MEMORY )
	int test_number                         = 0;
#endif

	/* Initialize test
	 */
	result = libcdata_range_list_initialize(
	          &allocation_table,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          2,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases: the file size ends before the end of the bitmap
	 */
	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          0x200,
	          0x100,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          16,
	          3,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_range_list_get_number_of_elements(
	          allocation_table,
	          &number_of_elements,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The unallocated ranges are block 1 and block 3
	 */
	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_elements",
	 number_of_elements,
	 2 );

	result = libcdata_range_list_get_range_by_index(
	          allocation_table,
	          0,
	          &range_offset,
	          &range_size,
	          &value,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_UINT64(
	 "range_offset",
	 range_offset,
	 (uint64_t) 0x100 + 128 );

	MSIECF_TEST_ASSERT_EQUAL_UINT64(
	 "range_size",
	 range_size,
	 (uint64_t) 128 );

	result = libcdata_range_list_get_range_by_index(
	          allocation_table,
	          1,
	          &range_offset,
	          &range_size,
	          &value,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Block 3 is the last block that starts before the end of the file
	 */
	MSIECF_TEST_ASSERT_EQUAL_UINT64(
	 "range_offset",
	 range_offset,
	 (uint64_t) 0x100 + ( 3 * 128 ) );

	MSIECF_TEST_ASSERT_EQUAL_UINT64(
	 "range_size",
	 range_size,
	 (uint64_t) 128 );

	/* Test error cases: the number of blocks exceeds the maximum allocation size
	 */
	result = libmsiecf_allocation_table_read_file_io_handle(
	          allocation_table,
	          file_io_handle,
	          0,
	          0x20000000,
	          0x20000000,
	          LIBMSIECF_DEFAULT_BLOCK_SIZE,
	          0xffffffffUL,
	          3,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	/* Make sure the function failed on the intended check
	 */
	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_EXCEEDS_MAXIMUM );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_MSIECF_TEST_MEMORY )

	/* Test error cases: inserting an unallocated range fails
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		result = libcdata_range_list_empty(
		          allocation_table,
		          NULL,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* The first memory allocation is that of the allocation table data
		 */
		msiecf_test_malloc_attempts_before_fail = 1;

		result = libmsiecf_allocation_table_read_file_io_handle(
		          allocation_table,
		          file_io_handle,
		          0,
		          ( test_number == 0 ) ? 0x200 : 0x100,
		          0x100,
		          LIBMSIECF_DEFAULT_BLOCK_SIZE,
		          16,
		          3,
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
	}
#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = msiecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcdata_range_list_free(
	          &allocation_table,
	          NULL,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( allocation_table != NULL )
	{
		libcdata_range_list_free(
		 &allocation_table,
		 NULL,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc MSIECF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] MSIECF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc MSIECF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] MSIECF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	MSIECF_TEST_UNREFERENCED_PARAMETER( argc )
	MSIECF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

	MSIECF_TEST_RUN(
	 "libmsiecf_allocation_table_read_file_io_handle",
	 msiecf_test_allocation_table_read_file_io_handle );

	MSIECF_TEST_RUN(
	 "libmsiecf_allocation_table_limits",
	 msiecf_test_allocation_table_limits );

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

