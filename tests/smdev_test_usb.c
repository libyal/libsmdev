/*
 * Library usb functions test program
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

#if defined( HAVE_LINUX_USBDEVICE_FS_H )
#include <linux/usbdevice_fs.h>
#endif

#if defined( HAVE_LINUX_USB_CH9_H )
#include <linux/usb/ch9.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( HAVE_STDARG_H ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ ) && !defined( LIBSMDEV_DLL_IMPORT ) && !defined( __SANITIZE_ADDRESS__ )
#define __USE_GNU
#include <dlfcn.h>
#undef __USE_GNU

#define HAVE_SMDEV_TEST_FUNCTION_HOOK	1
#endif

#include "smdev_test_libcerror.h"
#include "smdev_test_libcfile.h"
#include "smdev_test_libsmdev.h"
#include "smdev_test_macros.h"
#include "smdev_test_unused.h"

#include "../libsmdev/libsmdev_usb.h"

#if defined( __GNUC__ ) && !defined( LIBSMDEV_DLL_IMPORT )

#if defined( HAVE_LINUX_USB_CH9_H )

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )

static int (*smdev_test_real_ioctl)(int, unsigned long, ...) = NULL;
static int smdev_test_ioctl_mock_enabled                     = 0;

/* Custom ioctl for testing USB functions
 * Returns 0 if successful or -1 on error
 */
int ioctl(
     int fd,
     unsigned long request,
     ... )
{
	va_list argument_list;

	void *data = NULL;
	int result = 0;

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
#if defined( USBDEVFS_IOCTL )
		if( (uint32_t) request == (uint32_t) USBDEVFS_IOCTL )
		{
			return( 0 );
		}
#endif
#if defined( USBDEVFS_CONTROL )
		if( (uint32_t) request == (uint32_t) USBDEVFS_CONTROL )
		{
			return( 0 );
		}
#endif
#if defined( USBDEVFS_CONNECTINFO )
		if( (uint32_t) request == (uint32_t) USBDEVFS_CONNECTINFO )
		{
			if( data != NULL )
			{
				if( memory_set(
				     data,
				     0,
				     sizeof( struct usbdevfs_connectinfo ) ) == NULL )
				{
					return( -1 );
				}
			}
			return( 0 );
		}
#endif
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

#if defined( USBDEVFS_IOCTL )

/* Tests the libsmdev_usb_ioctl function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_usb_ioctl(
     void )
{
	uint8_t request_data[ 16 ];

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

	/* Test error cases
	 */
	result = libsmdev_usb_ioctl(
	          NULL,
	          0,
	          0,
	          request_data,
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
	result = libsmdev_usb_ioctl(
	          device_file,
	          0,
	          0,
	          request_data,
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

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular cases with mocked ioctl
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

	result = libsmdev_usb_ioctl(
	          device_file,
	          0,
	          0,
	          request_data,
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

#endif /* defined( USBDEVFS_IOCTL ) */

#if defined( USBDEVFS_CONTROL )

/* Tests the libsmdev_usb_control_command function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_usb_control_command(
     void )
{
	uint8_t buffer[ 64 ];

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

	/* Test error cases
	 */
	result = libsmdev_usb_control_command(
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          buffer,
	          64,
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

	result = libsmdev_usb_control_command(
	          device_file,
	          0,
	          0,
	          0,
	          0,
	          NULL,
	          64,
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

	result = libsmdev_usb_control_command(
	          device_file,
	          0,
	          0,
	          0,
	          0,
	          buffer,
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
	result = libsmdev_usb_control_command(
	          device_file,
	          0,
	          0,
	          0,
	          0,
	          buffer,
	          64,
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

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular cases with mocked ioctl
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

	result = libsmdev_usb_control_command(
	          device_file,
	          0,
	          0,
	          0,
	          0,
	          buffer,
	          64,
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

#endif /* defined( USBDEVFS_CONTROL ) */

#if defined( USBDEVFS_CONNECTINFO )

/* Tests the libsmdev_usb_test function
 * Returns 1 if successful or 0 if not
 */
int smdev_test_usb_test(
     void )
{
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

	/* Test error cases
	 */
	result = libsmdev_usb_test(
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

	/* Test on a closed file
	 */
	result = libsmdev_usb_test(
	          device_file,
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

#if defined( HAVE_SMDEV_TEST_FUNCTION_HOOK )
	/* Test regular cases with mocked ioctl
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

	result = libsmdev_usb_test(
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

#endif /* defined( USBDEVFS_CONNECTINFO ) */

#endif /* defined( HAVE_LINUX_USB_CH9_H ) */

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

#if defined( HAVE_LINUX_USB_CH9_H )

#if defined( USBDEVFS_IOCTL )

	SMDEV_TEST_RUN(
	 "libsmdev_usb_ioctl",
	 smdev_test_usb_ioctl );

#endif /* defined( USBDEVFS_IOCTL ) */

#if defined( USBDEVFS_CONTROL )

	SMDEV_TEST_RUN(
	 "libsmdev_usb_control_command",
	 smdev_test_usb_control_command );

#endif /* defined( USBDEVFS_CONTROL ) */

#if defined( USBDEVFS_CONNECTINFO )

	SMDEV_TEST_RUN(
	 "libsmdev_usb_test",
	 smdev_test_usb_test );

#endif /* defined( USBDEVFS_CONNECTINFO ) */

#endif /* defined( HAVE_LINUX_USB_CH9_H ) */

#endif /* defined( __GNUC__ ) && !defined( LIBSMDEV_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBSMDEV_DLL_IMPORT )
#if defined( HAVE_LINUX_USB_CH9_H )
#if defined( USBDEVFS_IOCTL ) || defined( USBDEVFS_CONTROL ) || defined( USBDEVFS_CONNECTINFO )

on_error:
	return( EXIT_FAILURE );

#endif
#endif
#endif
}
