/*
 * C library functions for testing
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz		                          gmail.com>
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

#include "msiecf_test_libc.h"

#if defined( HAVE_MSIECF_TEST_LIBC )

#include <signal.h>
#include <unistd.h>

#if !defined( __USE_GNU )
#define __USE_GNU
#include <dlfcn.h>
#undef __USE_GNU
#else
#include <dlfcn.h>
#endif

static int (*msiecf_test_real_close)(int) = NULL;
int msiecf_test_close_attempts_before_fail = -1;

/* Custom close for testing error cases
 * Returns 0 if successful or -1 on error
 */
int close(
       int file_descriptor )
{
	if( msiecf_test_real_close == NULL )
	{
		msiecf_test_real_close = dlsym(
		                          RTLD_NEXT,
		                          "close" );

		if( msiecf_test_real_close == NULL )
		{
			return( -1 );
		}
	}
	if( msiecf_test_close_attempts_before_fail == 0 )
	{
		msiecf_test_close_attempts_before_fail = -1;

		/* The descriptor is closed, so closing it again fails as well
		 */
		msiecf_test_real_close(
		 file_descriptor );

		return( -1 );
	}
	else if( msiecf_test_close_attempts_before_fail > 0 )
	{
		msiecf_test_close_attempts_before_fail--;
	}
	return( msiecf_test_real_close(
	         file_descriptor ) );
}

static int (*msiecf_test_real_fclose)(FILE *) = NULL;
int msiecf_test_fclose_attempts_before_fail = -1;

/* Custom fclose for testing error cases
 * Returns 0 if successful or EOF on error
 */
int fclose(
       FILE *stream )
{
	if( msiecf_test_real_fclose == NULL )
	{
		msiecf_test_real_fclose = dlsym(
		                           RTLD_NEXT,
		                           "fclose" );

		if( msiecf_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( msiecf_test_fclose_attempts_before_fail == 0 )
	{
		msiecf_test_fclose_attempts_before_fail = -1;

		/* The stream remains open
		 */
		return( EOF );
	}
	else if( msiecf_test_fclose_attempts_before_fail > 0 )
	{
		msiecf_test_fclose_attempts_before_fail--;
	}
	return( msiecf_test_real_fclose(
	         stream ) );
}

static int (*msiecf_test_real_setvbuf)(FILE *, char *, int, size_t) = NULL;
int msiecf_test_setvbuf_attempts_before_fail = -1;

/* Custom setvbuf for testing error cases
 * Returns 0 if successful or a non-zero value on error
 */
int setvbuf(
       FILE *stream,
       char *buffer,
       int mode,
       size_t size )
{
	if( msiecf_test_real_setvbuf == NULL )
	{
		msiecf_test_real_setvbuf = dlsym(
		                            RTLD_NEXT,
		                            "setvbuf" );

		if( msiecf_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( msiecf_test_setvbuf_attempts_before_fail == 0 )
	{
		msiecf_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( msiecf_test_setvbuf_attempts_before_fail > 0 )
	{
		msiecf_test_setvbuf_attempts_before_fail--;
	}
	return( msiecf_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

typedef void (*msiecf_test_signal_handler_t)(int);

static msiecf_test_signal_handler_t (*msiecf_test_real_signal)(int, msiecf_test_signal_handler_t) = NULL;
int msiecf_test_signal_attempts_before_fail                                                       = -1;

/* Custom signal for testing error cases
 * Returns the previous signal handler or SIG_ERR on error
 */
msiecf_test_signal_handler_t signal(
                              int signal_number,
                              msiecf_test_signal_handler_t signal_handler )
{
	if( msiecf_test_real_signal == NULL )
	{
		msiecf_test_real_signal = dlsym(
		                           RTLD_NEXT,
		                           "signal" );

		if( msiecf_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( msiecf_test_signal_attempts_before_fail == 0 )
	{
		msiecf_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( msiecf_test_signal_attempts_before_fail > 0 )
	{
		msiecf_test_signal_attempts_before_fail--;
	}
	return( msiecf_test_real_signal(
	         signal_number,
	         signal_handler ) );
}

#endif /* defined( HAVE_MSIECF_TEST_LIBC ) */
