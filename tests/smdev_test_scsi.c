/*
 * Library scsi functions test program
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
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDARG_H ) || defined( WINAPI )
#include <stdarg.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_IOCTL_H )
#include <sys/ioctl.h>
#endif

#if defined( HAVE_SCSI_SCSI_H )
#include <scsi/scsi.h>
#endif

#if defined( HAVE_SCSI_SCSI_IOCTL_H )
#include <scsi/scsi_ioctl.h>
#endif

#if defined( HAVE_SCSI_SG_H )
#include <scsi/sg.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( HAVE_STDARG_H ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ ) && !defined( LIBSMDEV_DLL_IMPORT ) && !defined( __SANITIZE_ADDRESS__ )
#define __USE_GNU
#include <dlfcn.h>
#undef __USE_GNU

#define HAVE_SMDEV_TEST_FUNCTION_HOOK	1
#endif

#if !defined( SCSI_IOCTL_GET_PCI )
#define SCSI_IOCTL_GET_PCI	0x5387
#endif

#include "smdev_test_libcerror.h"
#include "smdev_test_libcfile.h"
#include "smdev_test_libsmdev.h"
#include "smdev_test_macros.h"
#include "smdev_test_memory.h"
#include "smdev_test_unused.h"

#include "../libsmdev/libsmdev_scsi.h"

#if defined( __GNUC__ ) && !defined( LIBSMDEV_DLL_IMPORT )

#if defined( HAVE_SCSI_SG_H )

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )

static int (*smdev_test_real_ioctl)(int, unsigned long, ...) = NULL;
static const char *smdev_test_scsi_probe_host_string         = NULL;
static const uint8_t *smdev_test_scsi_response_data          = NULL;
static size_t smdev_test_scsi_response_data_size             = 0;
static unsigned int smdev_test_scsi_sg_io_info               = 0;
static int smdev_test_ioctl_mock_enabled                     = 0;

/* Custom ioctl for testing SCSI functions
 * Returns 0 if successful or -1 on error
 */
int ioctl(
     int fd,
     unsigned long request,
     ... )
{
	va_list argument_list;

	struct sg_io_hdr *sg_io_header = NULL;
	void *data                     = NULL;
	size_t copy_size               = 0;
	int result                     = 0;

	va_start(
	 argument_list,
	 request );

	data = va_arg(
	        argument_list,
	        void * );

	va_end(
	 argument_list );

	if( smdev_test_ioctl_mock_enabled != 0 )
	{
		if( request == (unsigned long) SG_IO )
		{
			sg_io_header = (struct sg_io_hdr *) data;

			if( sg_io_header != NULL )
			{
				sg_io_header->info = smdev_test_scsi_sg_io_info;

				if( ( smdev_test_scsi_response_data != NULL )
				 && ( sg_io_header->dxferp != NULL ) )
				{
					copy_size = smdev_test_scsi_response_data_size;

					if( copy_size > (size_t) sg_io_header->dxfer_len )
					{
						copy_size = (size_t) sg_io_header->dxfer_len;
					}
					if( memory_copy(
					     sg_io_header->dxferp,
					     smdev_test_scsi_response_data,
					     copy_size ) == NULL )
					{
						return( -1 );
					}
				}
			}
			return( 0 );
		}
		else if( request == (unsigned long) SCSI_IOCTL_SEND_COMMAND )
		{
			return( 0 );
		}
#if defined( SG_GET_SCSI_ID )
		else if( request == (unsigned long) SCSI_IOCTL_GET_IDLUN )
		{
			if( data != NULL )
			{
				if( memory_set(
				     data,
				     0,
				     8 ) == NULL )
				{
					return( -1 );
				}
			}
			return( 0 );
		}
#endif
#if defined( SCSI_IOCTL_PROBE_HOST )
		else if( request == (unsigned long) SCSI_IOCTL_PROBE_HOST )
		{
			if( ( data != NULL )
			 && ( smdev_test_scsi_probe_host_string != NULL ) )
			{
				copy_size = narrow_string_length(
				             smdev_test_scsi_probe_host_string ) + 1;

				if( copy_size > 128 )
				{
					copy_size = 128;
				}
				if( memory_copy(
				     data,
				     smdev_test_scsi_probe_host_string,
				     copy_size ) == NULL )
				{
					return( -1 );
				}
			}
			return( 0 );
		}
#endif /* defined( SCSI_IOCTL_PROBE_HOST ) */

		if( request == (unsigned long) SCSI_IOCTL_GET_PCI )
		{
			if( data != NULL )
			{
				if( memory_copy(
				     data,
				     "0000:00:1f.2",
				     13 ) == NULL )
				{
					return( -1 );
				}
			}
			return( 0 );
		}
	}
	if( smdev_test_real_ioctl == NULL )
	{
		smdev_test_real_ioctl = dlsym(
		                         RTLD_NEXT,
		                         "ioctl" );

		if( smdev_test_real_ioctl == NULL )
		{
			return( -1 );
		}
	}
	result = smdev_test_real_ioctl(
	          fd,
	          request,
	          data );

	return( result );
}

#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) */

/* Tests the libsmdev_scsi_command function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_scsi_command(
     void )
{
	uint8_t command[ 6 ];
	uint8_t response[ 64 ];
	uint8_t sense[ 32 ];

	libcerror_error_t *error     = NULL;
	libcfile_file_t *device_file = NULL;
	int result                   = 0;

	/* Initialize test
	 */
	if( memory_set(
	     command,
	     0,
	     sizeof( command ) ) == NULL )
	{
		goto on_error;
	}

	result = libcfile_file_initialize(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmdev_scsi_command(
	          NULL,
	          command,
	          6,
	          response,
	          64,
	          sense,
	          32,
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

	result = libsmdev_scsi_command(
	          device_file,
	          NULL,
	          6,
	          response,
	          64,
	          sense,
	          32,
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

	result = libsmdev_scsi_command(
	          device_file,
	          command,
	          (size_t) SSIZE_MAX + 1,
	          response,
	          64,
	          sense,
	          32,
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

	result = libsmdev_scsi_command(
	          device_file,
	          command,
	          6,
	          NULL,
	          64,
	          sense,
	          32,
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

	result = libsmdev_scsi_command(
	          device_file,
	          command,
	          6,
	          response,
	          (size_t) SSIZE_MAX + 1,
	          sense,
	          32,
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

	result = libsmdev_scsi_command(
	          device_file,
	          command,
	          6,
	          response,
	          64,
	          NULL,
	          32,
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

	result = libsmdev_scsi_command(
	          device_file,
	          command,
	          6,
	          response,
	          64,
	          sense,
	          (size_t) SSIZE_MAX + 1,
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

	/* Test on a closed file
	 */
	result = libsmdev_scsi_command(
	          device_file,
	          command,
	          6,
	          response,
	          64,
	          sense,
	          32,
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

#if defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libsmdev_scsi_command with memset failing
	 */
	smdev_test_memset_attempts_before_fail = 0;

	result = libsmdev_scsi_command(
	          device_file,
	          command,
	          6,
	          response,
	          64,
	          sense,
	          32,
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
#endif /* defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular and status-error cases with mocked SG_IO ioctl
	 */
	result = libcfile_file_open(
	          device_file,
	          "/dev/null",
	          LIBCFILE_OPEN_READ,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_scsi_sg_io_info         = SG_INFO_OK;
	smdev_test_scsi_response_data      = NULL;
	smdev_test_scsi_response_data_size = 0;
	smdev_test_ioctl_mock_enabled      = 1;

	result = libsmdev_scsi_command(
	          device_file,
	          command,
	          6,
	          response,
	          64,
	          sense,
	          32,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_scsi_sg_io_info = SG_INFO_CHECK;

	result = libsmdev_scsi_command(
	          device_file,
	          command,
	          6,
	          response,
	          64,
	          sense,
	          32,
	          &error );

	smdev_test_ioctl_mock_enabled = 0;
	smdev_test_scsi_sg_io_info    = SG_INFO_OK;

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcfile_file_close(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) */

	/* Clean up
	 */
	result = libcfile_file_free(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( device_file != NULL )
	{
		libcfile_file_free(
		 &device_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmdev_scsi_ioctrl function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_scsi_ioctrl(
     void )
{
	uint8_t request_data[ 16 ];

	libcerror_error_t *error     = NULL;
	libcfile_file_t *device_file = NULL;
	int result                   = 0;

	/* Initialize test
	 */
	if( memory_set(
	     request_data,
	     0,
	     sizeof( request_data ) ) == NULL )
	{
		goto on_error;
	}

	result = libcfile_file_initialize(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmdev_scsi_ioctrl(
	          NULL,
	          request_data,
	          16,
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

	/* Test on a closed file
	 */
	result = libsmdev_scsi_ioctrl(
	          device_file,
	          request_data,
	          16,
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

#if defined( HAVE_SMDEV_TEST_MEMORY )

	/* Test libsmdev_scsi_ioctrl with malloc failing
	 */
	smdev_test_malloc_attempts_before_fail = 0;

	result = libsmdev_scsi_ioctrl(
	          device_file,
	          request_data,
	          16,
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

	/* Test libsmdev_scsi_ioctrl with memset failing
	 */
	smdev_test_memset_attempts_before_fail = 0;

	result = libsmdev_scsi_ioctrl(
	          device_file,
	          request_data,
	          16,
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
	/* Test libsmdev_scsi_ioctrl with memcpy failing
	 */
	smdev_test_memcpy_attempts_before_fail = 0;

	result = libsmdev_scsi_ioctrl(
	          device_file,
	          request_data,
	          16,
	          &error );

	if( smdev_test_memcpy_attempts_before_fail != -1 )
	{
		smdev_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_SMDEV_TEST_MEMORY ) */

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular cases with mocked SCSI_IOCTL_SEND_COMMAND ioctl
	 */
	result = libcfile_file_open(
	          device_file,
	          "/dev/null",
	          LIBCFILE_OPEN_READ,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_ioctl_mock_enabled = 1;

	result = libsmdev_scsi_ioctrl(
	          device_file,
	          request_data,
	          16,
	          &error );

	smdev_test_ioctl_mock_enabled = 0;

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcfile_file_close(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) */

	/* Clean up
	 */
	result = libcfile_file_free(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( device_file != NULL )
	{
		libcfile_file_free(
		 &device_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmdev_scsi_inquiry function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_scsi_inquiry(
     void )
{
#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	uint8_t mock_response[ 64 ];
#endif
	uint8_t response[ 64 ];

	libcerror_error_t *error     = NULL;
	libcfile_file_t *device_file = NULL;
	ssize_t read_count           = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libcfile_file_initialize(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libsmdev_scsi_inquiry(
	              NULL,
	              0,
	              0,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libsmdev_scsi_inquiry(
	              device_file,
	              0,
	              0,
	              NULL,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libsmdev_scsi_inquiry(
	              device_file,
	              0,
	              0,
	              response,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test on a closed file
	 */
	read_count = libsmdev_scsi_inquiry(
	              device_file,
	              0,
	              0,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libsmdev_scsi_inquiry with memset failing
	 */
	smdev_test_memset_attempts_before_fail = 0;

	read_count = libsmdev_scsi_inquiry(
	              device_file,
	              0,
	              0,
	              response,
	              64,
	              &error );

	if( smdev_test_memset_attempts_before_fail != -1 )
	{
		smdev_test_memset_attempts_before_fail = -1;
	}
	else
	{
		SMDEV_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		SMDEV_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular and response-too-small cases with mocked SG_IO ioctl
	 */
	result = libcfile_file_open(
	          device_file,
	          "/dev/null",
	          LIBCFILE_OPEN_READ,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_set(
	     mock_response,
	     0,
	     sizeof( mock_response ) ) == NULL )
	{
		goto on_error;
	}
	mock_response[ 4 ] = 31;

	smdev_test_scsi_sg_io_info         = SG_INFO_OK;
	smdev_test_scsi_response_data      = mock_response;
	smdev_test_scsi_response_data_size = sizeof( mock_response );
	smdev_test_ioctl_mock_enabled      = 1;

	read_count = libsmdev_scsi_inquiry(
	              device_file,
	              0,
	              0,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 36 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test VPD inquiry
	 */
	mock_response[ 3 ] = 16;

	read_count = libsmdev_scsi_inquiry(
	              device_file,
	              1,
	              0x80,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 20 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test response buffer too small
	 */
	mock_response[ 4 ] = 100;

	read_count = libsmdev_scsi_inquiry(
	              device_file,
	              0,
	              0,
	              response,
	              64,
	              &error );

	smdev_test_ioctl_mock_enabled      = 0;
	smdev_test_scsi_response_data      = NULL;
	smdev_test_scsi_response_data_size = 0;

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcfile_file_close(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) */

	/* Clean up
	 */
	result = libcfile_file_free(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( device_file != NULL )
	{
		libcfile_file_free(
		 &device_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmdev_scsi_read_toc function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_scsi_read_toc(
     void )
{
#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	uint8_t mock_response[ 64 ];
#endif
	uint8_t response[ 64 ];

	libcerror_error_t *error     = NULL;
	libcfile_file_t *device_file = NULL;
	ssize_t read_count           = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libcfile_file_initialize(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libsmdev_scsi_read_toc(
	              NULL,
	              LIBSMDEV_SCSI_TOC_CDB_FORMAT_RAW_TOC,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libsmdev_scsi_read_toc(
	              device_file,
	              LIBSMDEV_SCSI_TOC_CDB_FORMAT_RAW_TOC,
	              NULL,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libsmdev_scsi_read_toc(
	              device_file,
	              LIBSMDEV_SCSI_TOC_CDB_FORMAT_RAW_TOC,
	              response,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test on a closed file
	 */
	read_count = libsmdev_scsi_read_toc(
	              device_file,
	              LIBSMDEV_SCSI_TOC_CDB_FORMAT_RAW_TOC,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libsmdev_scsi_read_toc with memset failing
	 */
	smdev_test_memset_attempts_before_fail = 0;

	read_count = libsmdev_scsi_read_toc(
	              device_file,
	              LIBSMDEV_SCSI_TOC_CDB_FORMAT_RAW_TOC,
	              response,
	              64,
	              &error );

	if( smdev_test_memset_attempts_before_fail != -1 )
	{
		smdev_test_memset_attempts_before_fail = -1;
	}
	else
	{
		SMDEV_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		SMDEV_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular and response-too-small cases with mocked SG_IO ioctl
	 */
	result = libcfile_file_open(
	          device_file,
	          "/dev/null",
	          LIBCFILE_OPEN_READ,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_set(
	     mock_response,
	     0,
	     sizeof( mock_response ) ) == NULL )
	{
		goto on_error;
	}
	mock_response[ 0 ] = 0x00;
	mock_response[ 1 ] = 0x10;

	smdev_test_scsi_sg_io_info         = SG_INFO_OK;
	smdev_test_scsi_response_data      = mock_response;
	smdev_test_scsi_response_data_size = sizeof( mock_response );
	smdev_test_ioctl_mock_enabled      = 1;

	read_count = libsmdev_scsi_read_toc(
	              device_file,
	              LIBSMDEV_SCSI_TOC_CDB_FORMAT_RAW_TOC,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test response buffer too small
	 */
	mock_response[ 0 ] = 0x01;
	mock_response[ 1 ] = 0x00;

	read_count = libsmdev_scsi_read_toc(
	              device_file,
	              LIBSMDEV_SCSI_TOC_CDB_FORMAT_RAW_TOC,
	              response,
	              64,
	              &error );

	smdev_test_ioctl_mock_enabled      = 0;
	smdev_test_scsi_response_data      = NULL;
	smdev_test_scsi_response_data_size = 0;

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcfile_file_close(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) */

	/* Clean up
	 */
	result = libcfile_file_free(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( device_file != NULL )
	{
		libcfile_file_free(
		 &device_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmdev_scsi_read_disc_information function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_scsi_read_disc_information(
     void )
{
	uint8_t response[ 64 ];

	libcerror_error_t *error     = NULL;
	libcfile_file_t *device_file = NULL;
	ssize_t read_count           = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libcfile_file_initialize(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
#if defined( WINAPI )
	result = libcfile_file_open_wide(
	          device_file,
	          L"\\\\.\\CDROM0",
	          LIBCFILE_OPEN_READ,
	          NULL );
#else
	result = libcfile_file_open(
	          device_file,
	          "/dev/cdrom",
	          LIBCFILE_OPEN_READ,
	          NULL );
#endif
	if( result == 1 )
	{
		read_count = libsmdev_scsi_read_disc_information(
		              device_file,
		              response,
		              64,
		              &error );

		SMDEV_TEST_ASSERT_NOT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libcfile_file_close(
		          device_file,
		          &error );

		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libsmdev_scsi_read_disc_information(
	              NULL,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libsmdev_scsi_read_disc_information(
	              device_file,
	              NULL,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libsmdev_scsi_read_disc_information(
	              device_file,
	              response,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test on a closed file
	 */
	read_count = libsmdev_scsi_read_disc_information(
	              device_file,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular and response-too-small cases with mocked SG_IO ioctl
	 */
	result = libcfile_file_open(
	          device_file,
	          "/dev/null",
	          LIBCFILE_OPEN_READ,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_set(
	     response,
	     0,
	     sizeof( response ) ) == NULL )
	{
		goto on_error;
	}
	response[ 0 ] = 0x00;
	response[ 1 ] = 0x20;

	smdev_test_scsi_sg_io_info         = SG_INFO_OK;
	smdev_test_scsi_response_data      = response;
	smdev_test_scsi_response_data_size = 2;
	smdev_test_ioctl_mock_enabled      = 1;

	read_count = libsmdev_scsi_read_disc_information(
	              device_file,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 32 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	response[ 0 ] = 0x01;
	response[ 1 ] = 0x00;

	read_count = libsmdev_scsi_read_disc_information(
	              device_file,
	              response,
	              64,
	              &error );

	smdev_test_ioctl_mock_enabled      = 0;
	smdev_test_scsi_response_data      = NULL;
	smdev_test_scsi_response_data_size = 0;

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcfile_file_close(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) */

	/* Clean up
	 */
	result = libcfile_file_free(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( device_file != NULL )
	{
		libcfile_file_free(
		 &device_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmdev_scsi_read_track_information function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_scsi_read_track_information(
     void )
{
	uint8_t response[ 64 ];

	libcerror_error_t *error     = NULL;
	libcfile_file_t *device_file = NULL;
	ssize_t read_count           = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libcfile_file_initialize(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
#if defined( WINAPI )
	result = libcfile_file_open_wide(
	          device_file,
	          L"\\\\.\\CDROM0",
	          LIBCFILE_OPEN_READ,
	          NULL );
#else
	result = libcfile_file_open(
	          device_file,
	          "/dev/cdrom",
	          LIBCFILE_OPEN_READ,
	          NULL );
#endif
	if( result == 1 )
	{
		read_count = libsmdev_scsi_read_track_information(
		              device_file,
		              0,
		              response,
		              64,
		              &error );

		SMDEV_TEST_ASSERT_NOT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libcfile_file_close(
		          device_file,
		          &error );

		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libsmdev_scsi_read_track_information(
	              NULL,
	              0,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libsmdev_scsi_read_track_information(
	              device_file,
	              0,
	              NULL,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libsmdev_scsi_read_track_information(
	              device_file,
	              0,
	              response,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test on a closed file
	 */
	read_count = libsmdev_scsi_read_track_information(
	              device_file,
	              0,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular and response-too-small cases with mocked SG_IO ioctl
	 */
	result = libcfile_file_open(
	          device_file,
	          "/dev/null",
	          LIBCFILE_OPEN_READ,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_set(
	     response,
	     0,
	     sizeof( response ) ) == NULL )
	{
		goto on_error;
	}
	response[ 0 ] = 0x00;
	response[ 1 ] = 0x24;

	smdev_test_scsi_sg_io_info         = SG_INFO_OK;
	smdev_test_scsi_response_data      = response;
	smdev_test_scsi_response_data_size = 2;
	smdev_test_ioctl_mock_enabled      = 1;

	read_count = libsmdev_scsi_read_track_information(
	              device_file,
	              0,
	              response,
	              64,
	              &error );

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 36 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	response[ 0 ] = 0x01;
	response[ 1 ] = 0x00;

	read_count = libsmdev_scsi_read_track_information(
	              device_file,
	              0,
	              response,
	              64,
	              &error );

	smdev_test_ioctl_mock_enabled      = 0;
	smdev_test_scsi_response_data      = NULL;
	smdev_test_scsi_response_data_size = 0;

	SMDEV_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcfile_file_close(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) */

	/* Clean up
	 */
	result = libcfile_file_free(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( device_file != NULL )
	{
		libcfile_file_free(
		 &device_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmdev_scsi_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_scsi_get_identifier(
     void )
{
	libcerror_error_t *error     = NULL;
	libcfile_file_t *device_file = NULL;
	int expected_result          = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libcfile_file_initialize(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
#if defined( WINAPI )
	result = libcfile_file_open_wide(
	          device_file,
	          L"\\\\.\\PhysicalDrive0",
	          LIBCFILE_OPEN_READ,
	          NULL );
#else
	result = libcfile_file_open(
	          device_file,
	          "/dev/sda",
	          LIBCFILE_OPEN_READ,
	          NULL );
#endif
	if( result == 1 )
	{
#if defined( SG_GET_SCSI_ID )
		expected_result = 1;
#else
		expected_result = 0;
#endif
		result = libsmdev_scsi_get_identifier(
		          device_file,
		          &error );

		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_result );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libcfile_file_close(
		          device_file,
		          &error );

		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test on a closed file
	 */
	result = libsmdev_scsi_get_identifier(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) && defined( SG_GET_SCSI_ID )
	/* Test regular cases with mocked SCSI_IOCTL_GET_IDLUN ioctl
	 */
	result = libcfile_file_open(
	          device_file,
	          "/dev/null",
	          LIBCFILE_OPEN_READ,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_ioctl_mock_enabled = 1;

	result = libsmdev_scsi_get_identifier(
	          device_file,
	          &error );

	smdev_test_ioctl_mock_enabled = 0;

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcfile_file_close(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) && defined( SG_GET_SCSI_ID ) */

	/* Test error cases
	 */
	result = libsmdev_scsi_get_identifier(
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

	/* Clean up
	 */
	result = libcfile_file_free(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( device_file != NULL )
	{
		libcfile_file_free(
		 &device_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmdev_scsi_get_bus_type function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_scsi_get_bus_type(
     void )
{
	libcerror_error_t *error     = NULL;
	libcfile_file_t *device_file = NULL;
	uint8_t bus_type             = 0;
	int expected_result          = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libcfile_file_initialize(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
#if defined( WINAPI )
	result = libcfile_file_open_wide(
	          device_file,
	          L"\\\\.\\PhysicalDrive0",
	          LIBCFILE_OPEN_READ,
	          NULL );
#else
	result = libcfile_file_open(
	          device_file,
	          "/dev/sda",
	          LIBCFILE_OPEN_READ,
	          NULL );
#endif
	if( result == 1 )
	{
#if defined( SCSI_IOCTL_PROBE_HOST )
		expected_result = 1;
#else
		expected_result = 0;
#endif
		result = libsmdev_scsi_get_bus_type(
		          device_file,
		          &bus_type,
		          &error );

		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_result );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libcfile_file_close(
		          device_file,
		          &error );

		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test on a closed file
	 */
	result = libsmdev_scsi_get_bus_type(
	          device_file,
	          &bus_type,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) && defined( SCSI_IOCTL_PROBE_HOST )
	/* Test bus type detection with mocked SCSI_IOCTL_PROBE_HOST ioctl
	 */
	result = libcfile_file_open(
	          device_file,
	          "/dev/null",
	          LIBCFILE_OPEN_READ,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_ioctl_mock_enabled = 1;

	smdev_test_scsi_probe_host_string = "ahci";

	result = libsmdev_scsi_get_bus_type(
	          device_file,
	          &bus_type,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_EQUAL_UINT8(
	 "bus_type",
	 bus_type,
	 LIBSMDEV_BUS_TYPE_ATA );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_scsi_probe_host_string = "pata_acpi";

	result = libsmdev_scsi_get_bus_type(
	          device_file,
	          &bus_type,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_EQUAL_UINT8(
	 "bus_type",
	 bus_type,
	 LIBSMDEV_BUS_TYPE_ATA );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_scsi_probe_host_string = "sata_nv";

	result = libsmdev_scsi_get_bus_type(
	          device_file,
	          &bus_type,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_EQUAL_UINT8(
	 "bus_type",
	 bus_type,
	 LIBSMDEV_BUS_TYPE_ATA );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_scsi_probe_host_string = "usb-storage";

	result = libsmdev_scsi_get_bus_type(
	          device_file,
	          &bus_type,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_EQUAL_UINT8(
	 "bus_type",
	 bus_type,
	 LIBSMDEV_BUS_TYPE_USB );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_scsi_probe_host_string = "SBP-2 IEEE-1394";

	result = libsmdev_scsi_get_bus_type(
	          device_file,
	          &bus_type,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_EQUAL_UINT8(
	 "bus_type",
	 bus_type,
	 LIBSMDEV_BUS_TYPE_FIREWIRE );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_scsi_probe_host_string = "SCSI emulation for USB Mass Storage devices";

	result = libsmdev_scsi_get_bus_type(
	          device_file,
	          &bus_type,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_EQUAL_UINT8(
	 "bus_type",
	 bus_type,
	 LIBSMDEV_BUS_TYPE_USB );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_scsi_probe_host_string = "unknown_host";

	result = libsmdev_scsi_get_bus_type(
	          device_file,
	          &bus_type,
	          &error );

	smdev_test_ioctl_mock_enabled     = 0;
	smdev_test_scsi_probe_host_string = NULL;

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_EQUAL_UINT8(
	 "bus_type",
	 bus_type,
	 LIBSMDEV_BUS_TYPE_UNKNOWN );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcfile_file_close(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) && defined( SCSI_IOCTL_PROBE_HOST ) */

	/* Test error cases
	 */
	result = libsmdev_scsi_get_bus_type(
	          NULL,
	          &bus_type,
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

	result = libsmdev_scsi_get_bus_type(
	          device_file,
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

	/* Clean up
	 */
	result = libcfile_file_free(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( device_file != NULL )
	{
		libcfile_file_free(
		 &device_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmdev_scsi_get_pci_bus_address function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_scsi_get_pci_bus_address(
     void )
{
	uint8_t pci_bus_address[ 32 ];

	libcerror_error_t *error     = NULL;
	libcfile_file_t *device_file = NULL;
	int result                   = 0;

	/* Initialize test
	 */
	result = libcfile_file_initialize(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NOT_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
#if defined( WINAPI )
	result = libcfile_file_open_wide(
	          device_file,
	          L"\\\\.\\PhysicalDrive0",
	          LIBCFILE_OPEN_READ,
	          NULL );
#else
	result = libcfile_file_open(
	          device_file,
	          "/dev/sda",
	          LIBCFILE_OPEN_READ,
	          NULL );
#endif
	if( result == 1 )
	{
		result = libsmdev_scsi_get_pci_bus_address(
		          device_file,
		          pci_bus_address,
		          32,
		          &error );

		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libcfile_file_close(
		          device_file,
		          &error );

		SMDEV_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		SMDEV_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test on a closed file
	 */
	result = libsmdev_scsi_get_pci_bus_address(
	          device_file,
	          pci_bus_address,
	          32,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular cases with mocked SCSI_IOCTL_GET_PCI ioctl
	 */
	result = libcfile_file_open(
	          device_file,
	          "/dev/null",
	          LIBCFILE_OPEN_READ,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	smdev_test_ioctl_mock_enabled = 1;

	result = libsmdev_scsi_get_pci_bus_address(
	          device_file,
	          pci_bus_address,
	          32,
	          &error );

	smdev_test_ioctl_mock_enabled = 0;

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcfile_file_close(
	          device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_SMDEV_TEST_FUNCTION_HOOK ) */

	/* Test error cases
	 */
	result = libsmdev_scsi_get_pci_bus_address(
	          NULL,
	          pci_bus_address,
	          32,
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

	result = libsmdev_scsi_get_pci_bus_address(
	          device_file,
	          NULL,
	          32,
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

	result = libsmdev_scsi_get_pci_bus_address(
	          device_file,
	          pci_bus_address,
	          (size_t) SSIZE_MAX + 1,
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

	result = libsmdev_scsi_get_pci_bus_address(
	          device_file,
	          pci_bus_address,
	          0,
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

#if defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libsmdev_scsi_get_pci_bus_address with memset failing
	 */
	smdev_test_memset_attempts_before_fail = 0;

	result = libsmdev_scsi_get_pci_bus_address(
	          device_file,
	          pci_bus_address,
	          32,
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
#endif /* defined( HAVE_SMDEV_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Clean up
	 */
	result = libcfile_file_free(
	          &device_file,
	          &error );

	SMDEV_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "device_file",
	 device_file );

	SMDEV_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( device_file != NULL )
	{
		libcfile_file_free(
		 &device_file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_SCSI_SG_H ) */

#endif /* defined( __GNUC__ ) && !defined( LIBSMDEV_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBSMDEV_DLL_IMPORT )

#if defined( HAVE_SCSI_SG_H )

	SMDEV_TEST_RUN(
	 "libsmdev_scsi_command",
	 smdev_test_scsi_command );

	SMDEV_TEST_RUN(
	 "libsmdev_scsi_ioctrl",
	 smdev_test_scsi_ioctrl );

	SMDEV_TEST_RUN(
	 "libsmdev_scsi_inquiry",
	 smdev_test_scsi_inquiry );

	SMDEV_TEST_RUN(
	 "libsmdev_scsi_read_toc",
	 smdev_test_scsi_read_toc );

	SMDEV_TEST_RUN(
	 "libsmdev_scsi_read_disc_information",
	 smdev_test_scsi_read_disc_information );

	SMDEV_TEST_RUN(
	 "libsmdev_scsi_read_track_information",
	 smdev_test_scsi_read_track_information );

	SMDEV_TEST_RUN(
	 "libsmdev_scsi_get_identifier",
	 smdev_test_scsi_get_identifier );

	SMDEV_TEST_RUN(
	 "libsmdev_scsi_get_bus_type",
	 smdev_test_scsi_get_bus_type );

	SMDEV_TEST_RUN(
	 "libsmdev_scsi_get_pci_bus_address",
	 smdev_test_scsi_get_pci_bus_address );

#endif /* defined( HAVE_SCSI_SG_H ) */

#endif /* defined( __GNUC__ ) && !defined( LIBSMDEV_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBSMDEV_DLL_IMPORT )
#if defined( HAVE_SCSI_SG_H )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_SCSI_SG_H ) */
#endif /* defined( __GNUC__ ) && !defined( LIBSMDEV_DLL_IMPORT ) */
}

