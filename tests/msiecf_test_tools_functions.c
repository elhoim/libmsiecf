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

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#include <stdio.h>

#include "msiecf_test_tools_functions.h"

#if defined( HAVE_MSIECF_TEST_LIBC )
#include <unistd.h>
#endif

/* Writes data to a file
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_tools_write_file(
     const char *filename,
     const uint8_t *data,
     size_t data_size )
{
	FILE *stream       = NULL;
	size_t write_count = 0;

	stream = fopen(
	          filename,
	          "wb" );

	if( stream == NULL )
	{
		return( -1 );
	}
	write_count = fwrite(
	               data,
	               1,
	               data_size,
	               stream );

	if( ( fclose(
	       stream ) != 0 )
	 || ( write_count != data_size ) )
	{
		remove(
		 filename );

		return( -1 );
	}
	return( 1 );
}

/* Creates a format version 5.2 file of 16384 bytes without cache directories and items
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_tools_create_empty_file(
     const char *filename )
{
	uint8_t data[ 0x4000 ];

	if( memory_set(
	     data,
	     0,
	     0x4000 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     data,
	     "Client UrlCache MMF Ver 5.2",
	     28 ) == NULL )
	{
		return( -1 );
	}
	/* The file size
	 */
	data[ 29 ] = 0x40;

	return( msiecf_test_tools_write_file(
	         filename,
	         data,
	         0x4000 ) );
}

/* Determines if the data written to a stream contains a specific string
 * Only the first 16384 bytes of the stream are searched
 * Returns 1 if the string was found, 0 if not or -1 on error
 */
int msiecf_test_tools_stream_contains(
     FILE *stream,
     const char *string )
{
	char data[ 0x4000 ];

	size_t data_offset   = 0;
	size_t data_size     = 0;
	size_t string_length = 0;

	string_length = narrow_string_length(
	                 string );

	if( fseek(
	     stream,
	     0,
	     SEEK_SET ) != 0 )
	{
		return( -1 );
	}
	data_size = fread(
	             data,
	             1,
	             0x4000,
	             stream );

	if( fseek(
	     stream,
	     0,
	     SEEK_END ) != 0 )
	{
		return( -1 );
	}
	for( data_offset = 0;
	     ( data_offset + string_length ) <= data_size;
	     data_offset++ )
	{
		if( memory_compare(
		     &( data[ data_offset ] ),
		     string,
		     string_length ) == 0 )
		{
			return( 1 );
		}
	}
	return( 0 );
}

#if defined( HAVE_MSIECF_TEST_LIBC )

/* Empties a stream
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_tools_stream_empty(
     FILE *stream )
{
	if( ( fflush(
	       stream ) != 0 )
	 || ( fseek(
	       stream,
	       0,
	       SEEK_SET ) != 0 )
	 || ( ftruncate(
	       fileno(
	        stream ),
	       0 ) != 0 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Restores stdout and stderr
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_tools_restore(
     int *saved_descriptors )
{
	int result = 1;

	fflush(
	 stdout );
	fflush(
	 stderr );

	if( ( dup2(
	       saved_descriptors[ 0 ],
	       1 ) == -1 )
	 || ( dup2(
	       saved_descriptors[ 1 ],
	       2 ) == -1 ) )
	{
		result = -1;
	}
	close(
	 saved_descriptors[ 0 ] );
	close(
	 saved_descriptors[ 1 ] );

	return( result );
}

/* Redirects stdout and stderr to a stream
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_tools_redirect(
     FILE *stream,
     int *saved_descriptors )
{
	fflush(
	 stdout );
	fflush(
	 stderr );

	saved_descriptors[ 0 ] = dup(
	                          1 );
	saved_descriptors[ 1 ] = dup(
	                          2 );

	if( ( saved_descriptors[ 0 ] == -1 )
	 || ( saved_descriptors[ 1 ] == -1 )
	 || ( dup2(
	       fileno(
	        stream ),
	       1 ) == -1 )
	 || ( dup2(
	       fileno(
	        stream ),
	       2 ) == -1 ) )
	{
		msiecf_test_tools_restore(
		 saved_descriptors );

		return( -1 );
	}
	return( 1 );
}

#endif /* defined( HAVE_MSIECF_TEST_LIBC ) */
