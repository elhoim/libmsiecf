/*
 * Tools msiecfexport program test program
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

#include <stdio.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "msiecf_test_libc.h"
#include "msiecf_test_libcerror.h"
#include "msiecf_test_libmsiecf.h"
#include "msiecf_test_macros.h"
#include "msiecf_test_memory.h"
#include "msiecf_test_rwlock.h"
#include "msiecf_test_tools_functions.h"
#include "msiecf_test_unused.h"

#include "../msiecftools/msiecftools_getopt.h"
#include "../msiecftools/msiecftools_libcnotify.h"
#include "../msiecftools/msiecftools_signal.h"
#include "../msiecftools/export_handle.h"

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )
#include "../libmsiecf/libmsiecf_file.h"
#endif

/* The program source is compiled with its main function renamed to msiecfexport_main
 */
#undef main
#undef wmain

#if defined( HAVE_MSIECF_TEST_LIBC ) && defined( HAVE_MSIECF_TEST_RWLOCK )
#define HAVE_MSIECF_TEST_PROGRAM	1

#include <unistd.h>

#endif

#if defined( HAVE_MSIECF_TEST_PROGRAM )

extern export_handle_t *msiecfexport_export_handle;
extern int msiecfexport_abort;

int msiecfexport_main(
     int argc,
     system_character_t * const argv[] );

void msiecfexport_signal_handler(
      msiecftools_signal_t signal );

/* Runs the program with stdout and stderr redirected to a stream and one function call failing
 * Returns the result of the program, or -1 on error
 */
int msiecf_test_tools_msiecfexport_run(
     FILE *stream,
     int argc,
     system_character_t * const argv[],
     int *fault_counter,
     int test_number,
     int *fault_was_used )
{
	int saved_descriptors[ 2 ] = { -1, -1 };
	int result                 = 0;

	if( msiecf_test_tools_redirect(
	     stream,
	     saved_descriptors ) != 1 )
	{
		return( -1 );
	}
	/* Make getopt start at the first argument again
	 */
#if defined( __GLIBC__ )
	optind = 0;
#else
	optind = 1;
#endif
	*fault_counter = test_number;

	result = msiecfexport_main(
	          argc,
	          argv );

	*fault_was_used = ( *fault_counter == -1 );
	*fault_counter  = -1;

	if( msiecf_test_tools_restore(
	     saved_descriptors ) != 1 )
	{
		return( -1 );
	}
	return( result );
}

/* Tests the msiecfexport program with functions that fail
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_tools_msiecfexport_faults(
     void )
{
	system_character_t *arguments[ 4 ] = {
		_SYSTEM_STRING( "msiecfexport" ), _SYSTEM_STRING( "-l" ), _SYSTEM_STRING( "msiecf_test_tools_msiecfexport_log.tmp" ), _SYSTEM_STRING( "msiecf_test_tools_msiecfexport_file.tmp" ) };

	int *fault_counters[ 8 ] = {
		&msiecf_test_malloc_attempts_before_fail,
		&msiecf_test_memset_attempts_before_fail,
		&msiecf_test_realloc_attempts_before_fail,
		&msiecf_test_pthread_rwlock_rdlock_attempts_before_fail,
		&msiecf_test_pthread_rwlock_destroy_attempts_before_fail,
		&msiecf_test_setvbuf_attempts_before_fail,
		&msiecf_test_close_attempts_before_fail,
		&msiecf_test_fclose_attempts_before_fail };

	/* Every message has to be reported for one of the failures. The last two messages
	 * require a memset that is not merged with the malloc by the compiler
	 */
	const char *messages[ 8 ] = {
		"Unable to initialize output settings.",
		"Unable to open:",
		"Unable to export file.",
		"Unable to close export handle.",
		"Unable to free export handle.",
		"Unable to close log handle.",
		"Unable to initialize export handle.",
		"Unable to initialize log handle." };

	int message_was_found[ 8 ] = {
		0, 0, 0, 0, 0, 0, 0, 0 };

#if defined( OPTIMIZATION_DISABLED )
	int number_of_required_messages = 8;
#else
	int number_of_required_messages = 6;
#endif
	FILE *stream       = NULL;
	int fault_index    = 0;
	int fault_was_used = 0;
	int found          = 0;
	int message_index  = 0;
	int result         = 0;
	int test_number    = 0;

	/* Initialize test
	 */
	result = msiecf_test_tools_create_empty_file(
	          "msiecf_test_tools_msiecfexport_file.tmp" );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stream = tmpfile();

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	/* Test error cases
	 */
	for( fault_index = 0;
	     fault_index < 8;
	     fault_index++ )
	{
		for( test_number = 0;
		     test_number < 512;
		     test_number++ )
		{
			result = msiecf_test_tools_msiecfexport_run(
			          stream,
			          4,
			          arguments,
			          fault_counters[ fault_index ],
			          test_number,
			          &fault_was_used );

			if( fault_was_used == 0 )
			{
				MSIECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 EXIT_SUCCESS );
			}
			else if( result != EXIT_SUCCESS )
			{
				MSIECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 EXIT_FAILURE );
			}
			for( message_index = 0;
			     message_index < 8;
			     message_index++ )
			{
				found = msiecf_test_tools_stream_contains(
				         stream,
				         messages[ message_index ] );

				MSIECF_TEST_ASSERT_NOT_EQUAL_INT(
				 "found",
				 found,
				 -1 );

				if( found != 0 )
				{
					/* A failure that is reported results in a failed program
					 */
					MSIECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 EXIT_FAILURE );

					message_was_found[ message_index ] = 1;
				}
			}
			result = msiecf_test_tools_stream_empty(
			          stream );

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
		 512 );
	}
	for( message_index = 0;
	     message_index < number_of_required_messages;
	     message_index++ )
	{
		if( message_was_found[ message_index ] == 0 )
		{
			fprintf(
			 stdout,
			 "Missing message: %s\n",
			 messages[ message_index ] );
		}
		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "message_was_found",
		 message_was_found[ message_index ],
		 1 );
	}
	/* Clean up
	 */
	fclose(
	 stream );

	remove(
	 "msiecf_test_tools_msiecfexport_file.tmp" );
	remove(
	 "msiecf_test_tools_msiecfexport_log.tmp" );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	remove(
	 "msiecf_test_tools_msiecfexport_file.tmp" );
	remove(
	 "msiecf_test_tools_msiecfexport_log.tmp" );

	return( 0 );
}

/* Tests the msiecfexport_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_tools_msiecfexport_signal_handler(
     void )
{
	libmsiecf_internal_file_t internal_file;

	FILE *stream                   = NULL;
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	libmsiecf_file_t *input_file   = NULL;
	int saved_descriptors[ 2 ]     = { -1, -1 };
	int result                     = 0;

	/* Initialize test
	 * The input file has no IO handle and therefore cannot be signalled
	 */
	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &internal_file,
	  0,
	  sizeof( libmsiecf_internal_file_t ) ) );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stream = tmpfile();

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	input_file                 = export_handle->input_file;
	export_handle->input_file  = (libmsiecf_file_t *) &internal_file;
	msiecfexport_export_handle = export_handle;

	/* Test error cases: the input file cannot be signalled and, in the second call,
	 * stdin has already been closed
	 */
	result = msiecf_test_tools_redirect(
	          stream,
	          saved_descriptors );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcnotify_stream_set(
	 stderr,
	 NULL );
	libcnotify_verbose_set(
	 1 );

	msiecfexport_signal_handler(
	 0 );

	msiecfexport_export_handle = NULL;

	msiecfexport_signal_handler(
	 0 );

	libcnotify_verbose_set(
	 0 );

	result = msiecf_test_tools_restore(
	          saved_descriptors );

	export_handle->input_file = input_file;

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "msiecfexport_abort",
	 msiecfexport_abort,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "export_handle->abort",
	 export_handle->abort,
	 1 );

	result = msiecf_test_tools_stream_contains(
	          stream,
	          "msiecfexport_signal_handler: unable to close stdin." );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	fclose(
	 stream );

	stream = NULL;

	result = export_handle_free(
	          &export_handle,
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
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	msiecfexport_export_handle = NULL;

	if( export_handle != NULL )
	{
		if( input_file != NULL )
		{
			export_handle->input_file = input_file;
		}
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_MSIECF_TEST_PROGRAM ) */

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

#if defined( HAVE_MSIECF_TEST_PROGRAM )

	MSIECF_TEST_RUN(
	 "msiecfexport_main_faults",
	 msiecf_test_tools_msiecfexport_faults );

	/* The signal handler closes stdin and is therefore tested last
	 */
	MSIECF_TEST_RUN(
	 "msiecfexport_signal_handler",
	 msiecf_test_tools_msiecfexport_signal_handler );

#endif /* defined( HAVE_MSIECF_TEST_PROGRAM ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_MSIECF_TEST_PROGRAM )

on_error:
	return( EXIT_FAILURE );

#endif
}
