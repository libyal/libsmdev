/*
 * Library support functions test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "smdev_test_libcerror.h"
#include "smdev_test_libsmdev.h"
#include "smdev_test_macros.h"
#include "smdev_test_memory.h"
#include "smdev_test_unused.h"

#define SMDEV_TEST_SUPPORT_FIXTURE_FILENAME	"smdev_test_support_fixture.raw"

/* Tests the libsmdev_get_version function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	version_string = libsmdev_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBSMDEV_VERSION_STRING,
	          9 );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libsmdev_get_access_flags_read function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_get_access_flags_read(
     void )
{
	int access_flags = 0;

	access_flags = libsmdev_get_access_flags_read();

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBSMDEV_ACCESS_FLAG_READ );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libsmdev_get_access_flags_read_write function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_get_access_flags_read_write(
     void )
{
	int access_flags = 0;

	access_flags = libsmdev_get_access_flags_read_write();

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 ( LIBSMDEV_ACCESS_FLAG_READ | LIBSMDEV_ACCESS_FLAG_WRITE ) );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libsmdev_get_access_flags_write function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_get_access_flags_write(
     void )
{
	int access_flags = 0;

	access_flags = libsmdev_get_access_flags_write();

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBSMDEV_ACCESS_FLAG_WRITE );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libsmdev_get_codepage function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_get_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int result               = 0;

	result = libsmdev_get_codepage(
	          &codepage,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmdev_get_codepage(
	          NULL,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libsmdev_set_codepage function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_set_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libsmdev_set_codepage(
	          0,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmdev_set_codepage(
	          -1,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libsmdev_check_device function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_check_device(
     void )
{
	FILE *fixture_stream     = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	fixture_stream = file_stream_open(
	                  SMDEV_TEST_SUPPORT_FIXTURE_FILENAME,
	                  FILE_STREAM_BINARY_OPEN_WRITE );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "fixture_stream",
	 fixture_stream );

	result = file_stream_close(
	          fixture_stream );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	fixture_stream = NULL;

	/* Test regular cases
	 */
	result = libsmdev_check_device(
	          SMDEV_TEST_SUPPORT_FIXTURE_FILENAME,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && !defined( __MINGW32__ )
	result = libsmdev_check_device(
	          "/dev/null",
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif
	/* Test error cases
	 */
	result = libsmdev_check_device(
	          NULL,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmdev_check_device(
	          "smdev_test_nonexistent_device_file",
	          &error );

	SMDEV_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) && !defined( WINAPI )

	/* Test libsmdev_check_device with memset failing
	 */
	smdev_test_memset_attempts_before_fail = 0;

	result = libsmdev_check_device(
	          SMDEV_TEST_SUPPORT_FIXTURE_FILENAME,
	          &error );

	if( smdev_test_memset_attempts_before_fail != -1 )
	{
		smdev_test_memset_attempts_before_fail = -1;
	}
	else
	{
		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SMDEV_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) && !defined( WINAPI ) */

	remove(
	 SMDEV_TEST_SUPPORT_FIXTURE_FILENAME );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( fixture_stream != NULL )
	{
		file_stream_close(
		 fixture_stream );
	}
	remove(
	 SMDEV_TEST_SUPPORT_FIXTURE_FILENAME );

	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libsmdev_check_device_wide function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_check_device_wide(
     void )
{
	FILE *fixture_stream     = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	fixture_stream = file_stream_open(
	                  SMDEV_TEST_SUPPORT_FIXTURE_FILENAME,
	                  FILE_STREAM_BINARY_OPEN_WRITE );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "fixture_stream",
	 fixture_stream );

	result = file_stream_close(
	          fixture_stream );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	fixture_stream = NULL;

	/* Test regular cases
	 */
	result = libsmdev_check_device_wide(
	          L"smdev_test_support_fixture.raw",
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with non-zero codepage
	 */
	result = libsmdev_set_codepage(
	          LIBSMDEV_CODEPAGE_WINDOWS_1252,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmdev_check_device_wide(
	          L"smdev_test_support_fixture.raw",
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmdev_set_codepage(
	          0,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && !defined( __MINGW32__ )
	result = libsmdev_check_device_wide(
	          L"/dev/null",
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif
	/* Test error cases
	 */
	result = libsmdev_check_device_wide(
	          NULL,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmdev_check_device_wide(
	          L"smdev_test_nonexistent_device_file",
	          &error );

	SMDEV_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SMDEV_TEST_MEMORY ) && !defined( WINAPI )

	/* Test libsmdev_check_device_wide with malloc failing
	 */
	smdev_test_malloc_attempts_before_fail = 0;

	result = libsmdev_check_device_wide(
	          L"smdev_test_support_fixture.raw",
	          &error );

	if( smdev_test_malloc_attempts_before_fail != -1 )
	{
		smdev_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SMDEV_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( OPTIMIZATION_DISABLED )

	/* Test libsmdev_check_device_wide with memset failing
	 */
	smdev_test_memset_attempts_before_fail = 0;

	result = libsmdev_check_device_wide(
	          L"smdev_test_support_fixture.raw",
	          &error );

	if( smdev_test_memset_attempts_before_fail != -1 )
	{
		smdev_test_memset_attempts_before_fail = -1;
	}
	else
	{
		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SMDEV_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_SMDEV_TEST_MEMORY ) && !defined( WINAPI ) */

	remove(
	 SMDEV_TEST_SUPPORT_FIXTURE_FILENAME );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( fixture_stream != NULL )
	{
		file_stream_close(
		 fixture_stream );
	}
	libsmdev_set_codepage(
	 0,
	 NULL );

	remove(
	 SMDEV_TEST_SUPPORT_FIXTURE_FILENAME );

	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc SMDEV_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] SMDEV_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc SMDEV_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] SMDEV_TEST_ATTRIBUTE_UNUSED )
#endif
{
	SMDEV_TEST_UNREFERENCED_PARAMETER( argc )
	SMDEV_TEST_UNREFERENCED_PARAMETER( argv )

	SMDEV_TEST_RUN(
	 "libsmdev_get_version",
	 smdev_test_get_version );

	SMDEV_TEST_RUN(
	 "libsmdev_get_access_flags_read",
	 smdev_test_get_access_flags_read );

	SMDEV_TEST_RUN(
	 "libsmdev_get_access_flags_read_write",
	 smdev_test_get_access_flags_read_write );

	SMDEV_TEST_RUN(
	 "libsmdev_get_access_flags_write",
	 smdev_test_get_access_flags_write );

	SMDEV_TEST_RUN(
	 "libsmdev_get_codepage",
	 smdev_test_get_codepage );

	SMDEV_TEST_RUN(
	 "libsmdev_set_codepage",
	 smdev_test_set_codepage );

	SMDEV_TEST_RUN(
	 "libsmdev_check_device",
	 smdev_test_check_device );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	SMDEV_TEST_RUN(
	 "libsmdev_check_device_wide",
	 smdev_test_check_device_wide );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

