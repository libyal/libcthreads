/*
 * Library thread pool type test program
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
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

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define CTHREADS_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( CTHREADS_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef CTHREADS_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include <errno.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ )
#define HAVE_CTHREADS_TEST_FUNCTION_HOOK	1
#endif

#include "cthreads_test_libcerror.h"
#include "cthreads_test_libcthreads.h"
#include "cthreads_test_macros.h"
#include "cthreads_test_memory.h"
#include "cthreads_test_unused.h"

#include "../libcthreads/libcthreads_thread_pool.h"

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )

static int (*cthreads_test_real_pthread_create)(pthread_t *, const pthread_attr_t *, void *(*)(void *), void *) = NULL;
int cthreads_test_pthread_create_attempts_before_fail                                                           = -1;
int cthreads_test_pthread_create_fail_return_value                                                              = EBUSY;

/* Custom pthread_create for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_create(
     pthread_t *thread,
     const pthread_attr_t *attr,
     void *(*start_routine)(void *),
     void *arg )
{
	int result = 0;

	if( cthreads_test_real_pthread_create == NULL )
	{
		cthreads_test_real_pthread_create = dlsym(
		                                     RTLD_NEXT,
		                                     "pthread_create" );

		if( cthreads_test_real_pthread_create == NULL )
		{
			return( EBUSY );
		}
	}
	if( cthreads_test_pthread_create_attempts_before_fail == 0 )
	{
		cthreads_test_pthread_create_attempts_before_fail = -1;

		return( cthreads_test_pthread_create_fail_return_value );
	}
	else if( cthreads_test_pthread_create_attempts_before_fail > 0 )
	{
		cthreads_test_pthread_create_attempts_before_fail--;
	}
	result = cthreads_test_real_pthread_create(
	          thread,
	          attr,
	          start_routine,
	          arg );

	return( result );
}

static int (*cthreads_test_real_pthread_join)(pthread_t, void **) = NULL;
int cthreads_test_pthread_join_attempts_before_fail               = -1;
int cthreads_test_pthread_join_fail_return_value                  = EBUSY;

/* Custom pthread_join for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_join(
     pthread_t thread,
     void **retval )
{
	int result = 0;

	if( cthreads_test_real_pthread_join == NULL )
	{
		cthreads_test_real_pthread_join = dlsym(
		                                   RTLD_NEXT,
		                                   "pthread_join" );

		if( cthreads_test_real_pthread_join == NULL )
		{
			return( EBUSY );
		}
	}
	if( cthreads_test_pthread_join_attempts_before_fail == 0 )
	{
		/* Join the thread otherwise it can enter a nondeterministic state
		 */
		cthreads_test_real_pthread_join(
		 thread,
		 retval );

		cthreads_test_pthread_join_attempts_before_fail = -1;

		return( cthreads_test_pthread_join_fail_return_value );
	}
	else if( cthreads_test_pthread_join_attempts_before_fail > 0 )
	{
		cthreads_test_pthread_join_attempts_before_fail--;
	}
	result = cthreads_test_real_pthread_join(
	          thread,
	          retval );

	return( result );
}

static int (*cthreads_test_real_pthread_mutex_lock)(pthread_mutex_t *) = NULL;
volatile int cthreads_test_pthread_mutex_lock_attempts_before_fail     = -1;

/* Custom pthread_mutex_lock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_mutex_lock(
     pthread_mutex_t *mutex )
{
	int result = 0;

	if( cthreads_test_real_pthread_mutex_lock == NULL )
	{
		cthreads_test_real_pthread_mutex_lock = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_mutex_lock" );

		if( cthreads_test_real_pthread_mutex_lock == NULL )
		{
			return( EBUSY );
		}
	}
	if( cthreads_test_pthread_mutex_lock_attempts_before_fail == 0 )
	{
		cthreads_test_pthread_mutex_lock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( cthreads_test_pthread_mutex_lock_attempts_before_fail > 0 )
	{
		cthreads_test_pthread_mutex_lock_attempts_before_fail--;
	}
	result = cthreads_test_real_pthread_mutex_lock(
	          mutex );

	return( result );
}

static int (*cthreads_test_real_pthread_mutex_unlock)(pthread_mutex_t *) = NULL;
int cthreads_test_pthread_mutex_unlock_attempts_before_fail              = -1;

/* Custom pthread_mutex_unlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_mutex_unlock(
     pthread_mutex_t *mutex )
{
	int result = 0;

	if( cthreads_test_real_pthread_mutex_unlock == NULL )
	{
		cthreads_test_real_pthread_mutex_unlock = dlsym(
		                                           RTLD_NEXT,
		                                           "pthread_mutex_unlock" );

		if( cthreads_test_real_pthread_mutex_unlock == NULL )
		{
			return( EBUSY );
		}
	}
	if( cthreads_test_pthread_mutex_unlock_attempts_before_fail == 0 )
	{
		cthreads_test_pthread_mutex_unlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( cthreads_test_pthread_mutex_unlock_attempts_before_fail > 0 )
	{
		cthreads_test_pthread_mutex_unlock_attempts_before_fail--;
	}
	result = cthreads_test_real_pthread_mutex_unlock(
	          mutex );

	return( result );
}

static int (*cthreads_test_real_pthread_cond_broadcast)(pthread_cond_t *) = NULL;
int cthreads_test_pthread_cond_broadcast_attempts_before_fail             = -1;

/* Custom pthread_cond_broadcast for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_cond_broadcast(
     pthread_cond_t *cond )
{
	int result = 0;

	if( cthreads_test_real_pthread_cond_broadcast == NULL )
	{
		cthreads_test_real_pthread_cond_broadcast = dlsym(
		                                             RTLD_NEXT,
		                                             "pthread_cond_broadcast" );

		if( cthreads_test_real_pthread_cond_broadcast == NULL )
		{
			return( EBUSY );
		}
	}
	if( cthreads_test_pthread_cond_broadcast_attempts_before_fail == 0 )
	{
		cthreads_test_real_pthread_cond_broadcast(
		 cond );

		cthreads_test_pthread_cond_broadcast_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( cthreads_test_pthread_cond_broadcast_attempts_before_fail > 0 )
	{
		cthreads_test_pthread_cond_broadcast_attempts_before_fail--;
	}
	result = cthreads_test_real_pthread_cond_broadcast(
	          cond );

	return( result );
}

static int (*cthreads_test_real_pthread_cond_wait)(pthread_cond_t *, pthread_mutex_t *) = NULL;
int cthreads_test_pthread_cond_wait_attempts_before_fail                                = -1;

/* Custom pthread_cond_wait for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_cond_wait(
     pthread_cond_t *cond,
     pthread_mutex_t *mutex )
{
	int result = 0;

	if( cthreads_test_real_pthread_cond_wait == NULL )
	{
		cthreads_test_real_pthread_cond_wait = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_cond_wait" );

		if( cthreads_test_real_pthread_cond_wait == NULL )
		{
			return( EBUSY );
		}
	}
	if( cthreads_test_pthread_cond_wait_attempts_before_fail == 0 )
	{
		cthreads_test_pthread_cond_wait_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( cthreads_test_pthread_cond_wait_attempts_before_fail > 0 )
	{
		cthreads_test_pthread_cond_wait_attempts_before_fail--;
	}
	result = cthreads_test_real_pthread_cond_wait(
	          cond,
	          mutex );

	return( result );
}

static int (*cthreads_test_real_pthread_cond_destroy)(pthread_cond_t *) = NULL;
int cthreads_test_pthread_cond_destroy_attempts_before_fail             = -1;

/* Custom pthread_cond_destroy for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_cond_destroy(
     pthread_cond_t *cond )
{
	int result = 0;

	if( cthreads_test_real_pthread_cond_destroy == NULL )
	{
		cthreads_test_real_pthread_cond_destroy = dlsym(
		                                           RTLD_NEXT,
		                                           "pthread_cond_destroy" );

		if( cthreads_test_real_pthread_cond_destroy == NULL )
		{
			return( EBUSY );
		}
	}
	if( cthreads_test_pthread_cond_destroy_attempts_before_fail == 0 )
	{
		cthreads_test_real_pthread_cond_destroy(
		 cond );

		cthreads_test_pthread_cond_destroy_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( cthreads_test_pthread_cond_destroy_attempts_before_fail > 0 )
	{
		cthreads_test_pthread_cond_destroy_attempts_before_fail--;
	}
	result = cthreads_test_real_pthread_cond_destroy(
	          cond );

	return( result );
}

static int (*cthreads_test_real_pthread_mutex_destroy)(pthread_mutex_t *) = NULL;
int cthreads_test_pthread_mutex_destroy_attempts_before_fail              = -1;

/* Custom pthread_mutex_destroy for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_mutex_destroy(
     pthread_mutex_t *mutex )
{
	int result = 0;

	if( cthreads_test_real_pthread_mutex_destroy == NULL )
	{
		cthreads_test_real_pthread_mutex_destroy = dlsym(
		                                            RTLD_NEXT,
		                                            "pthread_mutex_destroy" );

		if( cthreads_test_real_pthread_mutex_destroy == NULL )
		{
			return( EBUSY );
		}
	}
	if( cthreads_test_pthread_mutex_destroy_attempts_before_fail == 0 )
	{
		cthreads_test_real_pthread_mutex_destroy(
		 mutex );

		cthreads_test_pthread_mutex_destroy_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( cthreads_test_pthread_mutex_destroy_attempts_before_fail > 0 )
	{
		cthreads_test_pthread_mutex_destroy_attempts_before_fail--;
	}
	result = cthreads_test_real_pthread_mutex_destroy(
	          mutex );

	return( result );
}

volatile int cthreads_test_pop_error_ready = 0;

#endif /* defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK ) */

libcthreads_lock_t *cthreads_test_lock  = NULL;
int cthreads_test_expected_queued_value = 0;
int cthreads_test_queued_value          = 0;
int cthreads_test_number_of_iterations  = 497;
int cthreads_test_number_of_values      = 32;

/* The thread pool callback function
 * Returns 1 if successful or -1 on error
 */
int cthreads_test_thread_pool_callback_function(
     intptr_t *value,
     void *arguments CTHREADS_TEST_ATTRIBUTE_UNUSED )
{
	libcerror_error_t *error = NULL;
	static char *function    = "cthreads_test_thread_pool_callback_function";
	int result               = 0;

	CTHREADS_TEST_UNREFERENCED_PARAMETER( arguments )

	if( value == NULL )
	{
		libcerror_error_set(
		 &error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid value.",
		 function );

		goto on_error;
	}
	result = libcthreads_lock_grab(
	          cthreads_test_lock,
	          &error );

	if( result != 1 )
	{
		libcerror_error_set(
		 &error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to grab lock.",
		 function );

		goto on_error;
	}
	cthreads_test_queued_value += *( (int *) value );

	result = libcthreads_lock_release(
	          cthreads_test_lock,
	          &error );

	if( result != 1 )
	{
		libcerror_error_set(
		 &error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to release lock.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stderr );

		libcerror_error_free(
		 &error );
	}
	return( -1 );
}

/* The thread pool callback function that returns -1
 * Returns -1 on error
 */
int cthreads_test_thread_pool_error_callback_function(
     intptr_t *value CTHREADS_TEST_ATTRIBUTE_UNUSED,
     void *arguments CTHREADS_TEST_ATTRIBUTE_UNUSED )
{
	CTHREADS_TEST_UNREFERENCED_PARAMETER( value )
	CTHREADS_TEST_UNREFERENCED_PARAMETER( arguments )

	return( -1 );
}

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )

/* The thread pool callback function that arms a pop failure on the next loop iteration
 * Returns 1 if successful or -1 on error
 */
int cthreads_test_thread_pool_pop_error_callback_function(
     intptr_t *value CTHREADS_TEST_ATTRIBUTE_UNUSED,
     void *arguments CTHREADS_TEST_ATTRIBUTE_UNUSED )
{
	CTHREADS_TEST_UNREFERENCED_PARAMETER( value )
	CTHREADS_TEST_UNREFERENCED_PARAMETER( arguments )

	cthreads_test_pthread_mutex_lock_attempts_before_fail = 0;

	__sync_synchronize();

	cthreads_test_pop_error_ready = 1;

	return( 1 );
}

#endif /* defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK ) */

/* Waits until the worker thread of a thread pool is parked in the test
 * callback function and the pool queue has the expected number of values.
 * The caller must hold the test lock and must have queued at least one
 * value to the pool that the worker thread pops, which the worker thread
 * cannot process while the test lock is held.
 *
 * While the test lock is held, the worker thread is blocked in the lock grab
 * of the test callback function once it has popped a value. This function
 * waits on the full condition while holding the condition mutex until the
 * worker thread has popped a value and released the condition mutex, so that
 * fail-once test hooks cannot be consumed by the worker thread anymore and
 * without relying on an unlocked busy-wait loop.
 *
 * Returns 1 if successful or -1 on error
 */
int cthreads_test_thread_pool_wait_for_worker_parking(
     libcthreads_thread_pool_t *thread_pool,
     int expected_number_of_values,
     libcerror_error_t **error )
{
	libcthreads_internal_thread_pool_t *internal_thread_pool = NULL;
	static char *function                                    = "cthreads_test_thread_pool_wait_for_worker_parking";

	if( thread_pool == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid thread pool.",
		 function );

		return( -1 );
	}
	internal_thread_pool = (libcthreads_internal_thread_pool_t *) thread_pool;

	if( libcthreads_mutex_grab(
	     internal_thread_pool->condition_mutex,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to grab condition mutex.",
		 function );

		return( -1 );
	}
	while( internal_thread_pool->number_of_values != expected_number_of_values )
	{
		if( libcthreads_condition_wait(
		     internal_thread_pool->full_condition,
		     internal_thread_pool->condition_mutex,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
			 "%s: unable to wait for full condition.",
			 function );

			libcthreads_mutex_release(
			 internal_thread_pool->condition_mutex,
			 NULL );

			return( -1 );
		}
	}
	if( libcthreads_mutex_release(
	     internal_thread_pool->condition_mutex,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to release condition mutex.",
		 function );

		return( -1 );
	}
	return( 1 );
}

/* Tests the libcthreads_thread_pool_create function
 * Returns 1 if successful or 0 if not
 */
int cthreads_test_thread_pool_create(
     void )
{
	libcerror_error_t *error                           = NULL;
	libcthreads_thread_pool_t *thread_pool             = NULL;
	int result                                         = 0;

#if defined( HAVE_CTHREADS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int number_of_malloc_fail_tests                    = 6;
	int number_of_memset_fail_tests                    = 6;
	int test_number                                    = 0;
#endif

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )
	libcthreads_thread_attributes_t *thread_attributes = NULL;
#endif

	/* Test regular cases
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          8,
	          32,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_pool",
	 thread_pool );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "thread_pool",
	 thread_pool );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcthreads_thread_pool_create(
	          NULL,
	          NULL,
	          8,
	          32,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	thread_pool = (libcthreads_thread_pool_t *) 0x12345678UL;

	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          8,
	          32,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	thread_pool = NULL;

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcthreads_thread_pool_create with an invalid number of threads value
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          0,
	          32,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcthreads_thread_pool_create with an invalid maximum number of values value
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          8,
	          0,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcthreads_thread_pool_create with an invalid callback function
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          8,
	          32,
	          NULL,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CTHREADS_TEST_MEMORY )
#if defined( OPTIMIZATION_DISABLED )

	/* This test is conditionally enabled because implementations of
	 * pthread_create will use a non-optimized malloc and memset and
	 * will still return success.
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libcthreads_thread_pool_create with malloc failing
		 */
		cthreads_test_malloc_attempts_before_fail = test_number;

		result = libcthreads_thread_pool_create(
		          &thread_pool,
		          NULL,
		          2,
		          32,
		          &cthreads_test_thread_pool_callback_function,
		          NULL,
		          &error );

		if( cthreads_test_malloc_attempts_before_fail != -1 )
		{
			cthreads_test_malloc_attempts_before_fail = -1;

			if( thread_pool != NULL )
			{
				libcthreads_thread_pool_join(
				 &thread_pool,
				 NULL );
			}
		}
		else
		{
			CTHREADS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CTHREADS_TEST_ASSERT_IS_NULL(
			 "thread_pool",
			 thread_pool );

			CTHREADS_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libcthreads_thread_pool_create with memset failing
		 */
		cthreads_test_memset_attempts_before_fail = test_number;

		result = libcthreads_thread_pool_create(
		          &thread_pool,
		          NULL,
		          2,
		          32,
		          &cthreads_test_thread_pool_callback_function,
		          NULL,
		          &error );

		if( cthreads_test_memset_attempts_before_fail != -1 )
		{
			cthreads_test_memset_attempts_before_fail = -1;

			if( thread_pool != NULL )
			{
				libcthreads_thread_pool_join(
				 &thread_pool,
				 NULL );
			}
		}
		else
		{
			CTHREADS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CTHREADS_TEST_ASSERT_IS_NULL(
			 "thread_pool",
			 thread_pool );

			CTHREADS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_CTHREADS_TEST_MEMORY ) */

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )

	result = libcthreads_thread_attributes_initialize(
	          &thread_attributes,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_attributes",
	 thread_attributes );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libcthreads_thread_pool_create with pthread_create returning EAGAIN
	 */
	cthreads_test_pthread_create_attempts_before_fail = 0;
	cthreads_test_pthread_create_fail_return_value    = EAGAIN;

	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          thread_attributes,
	          2,
	          32,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	if( cthreads_test_pthread_create_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_create_attempts_before_fail = -1;

		if( thread_pool != NULL )
		{
			libcthreads_thread_pool_join(
			 &thread_pool,
			 NULL );
		}
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "thread_pool",
		 thread_pool );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	result = libcthreads_thread_attributes_free(
	          &thread_attributes,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "thread_attributes",
	 thread_attributes );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libcthreads_thread_pool_create with pthread_create returning EBUSY on second thread
	 */
	cthreads_test_pthread_create_attempts_before_fail = 1;
	cthreads_test_pthread_create_fail_return_value    = EBUSY;

	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          2,
	          32,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	if( cthreads_test_pthread_create_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_create_attempts_before_fail = -1;

		if( thread_pool != NULL )
		{
			libcthreads_thread_pool_join(
			 &thread_pool,
			 NULL );
		}
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "thread_pool",
		 thread_pool );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )
	if( thread_attributes != NULL )
	{
		libcthreads_thread_attributes_free(
		 &thread_attributes,
		 NULL );
	}
#endif
	if( thread_pool != NULL )
	{
		libcthreads_thread_pool_join(
		 &thread_pool,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBCTHREADS_DLL_IMPORT )

/* Tests the libcthreads_internal_thread_pool_pop function
 * Returns 1 if successful or 0 if not
 */
int cthreads_test_internal_thread_pool_pop(
     void )
{
	libcerror_error_t *error               = NULL;
	libcthreads_thread_pool_t *thread_pool = NULL;
	intptr_t *value                        = NULL;
	intptr_t **values_array                = NULL;
	int gate_held                          = 0;
	int queued_value1                      = 10;
	int result                             = 0;

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )
	int queued_value2                      = 20;
#endif

	/* Test error cases
	 */
	result = libcthreads_internal_thread_pool_pop(
	          NULL,
	          &value,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libcthreads_lock_initialize(
	          &cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_pool",
	 thread_pool );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_lock_grab(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 1;

	result = libcthreads_thread_pool_push(
	          thread_pool,
	          (intptr_t *) &queued_value1,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = cthreads_test_thread_pool_wait_for_worker_parking(
	          thread_pool,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	values_array = ( (libcthreads_internal_thread_pool_t *) thread_pool )->values_array;

	( (libcthreads_internal_thread_pool_t *) thread_pool )->values_array = NULL;

	result = libcthreads_internal_thread_pool_pop(
	          (libcthreads_internal_thread_pool_t *) thread_pool,
	          &value,
	          &error );

	( (libcthreads_internal_thread_pool_t *) thread_pool )->values_array = values_array;

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcthreads_internal_thread_pool_pop(
	          (libcthreads_internal_thread_pool_t *) thread_pool,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )

	/* Test libcthreads_internal_thread_pool_pop with pthread_mutex_lock failing
	 */
	cthreads_test_pthread_mutex_lock_attempts_before_fail = 0;

	result = libcthreads_internal_thread_pool_pop(
	          (libcthreads_internal_thread_pool_t *) thread_pool,
	          &value,
	          &error );

	if( cthreads_test_pthread_mutex_lock_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_mutex_lock_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_internal_thread_pool_pop with pthread_cond_wait failing
	 */
	cthreads_test_pthread_cond_wait_attempts_before_fail = 0;

	result = libcthreads_internal_thread_pool_pop(
	          (libcthreads_internal_thread_pool_t *) thread_pool,
	          &value,
	          &error );

	if( cthreads_test_pthread_cond_wait_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_cond_wait_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_internal_thread_pool_pop with pthread_cond_broadcast failing
	 */
	result = libcthreads_thread_pool_push(
	          thread_pool,
	          (intptr_t *) &queued_value2,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_pthread_cond_broadcast_attempts_before_fail = 0;

	result = libcthreads_internal_thread_pool_pop(
	          (libcthreads_internal_thread_pool_t *) thread_pool,
	          &value,
	          &error );

	if( cthreads_test_pthread_cond_broadcast_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_cond_broadcast_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_internal_thread_pool_pop with pthread_mutex_unlock failing
	 */
	result = libcthreads_thread_pool_push(
	          thread_pool,
	          (intptr_t *) &queued_value2,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_pthread_mutex_unlock_attempts_before_fail = 0;

	result = libcthreads_internal_thread_pool_pop(
	          (libcthreads_internal_thread_pool_t *) thread_pool,
	          &value,
	          &error );

	if( cthreads_test_pthread_mutex_unlock_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_mutex_unlock_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libcthreads_mutex_release(
		          ( (libcthreads_internal_thread_pool_t *) thread_pool )->condition_mutex,
		          &error );

		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK ) */

	/* Clean up
	 */
	result = libcthreads_lock_release(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 0;

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "thread_pool",
	 thread_pool );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_lock_free(
	          &cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( gate_held != 0 )
	{
		libcthreads_lock_release(
		 cthreads_test_lock,
		 NULL );
	}
	if( thread_pool != NULL )
	{
		libcthreads_thread_pool_join(
		 &thread_pool,
		 NULL );
	}
	if( cthreads_test_lock != NULL )
	{
		libcthreads_lock_free(
		 &cthreads_test_lock,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCTHREADS_DLL_IMPORT ) */

/* Tests the libcthreads_thread_pool_join function
 * Returns 1 if successful or 0 if not
 */
int cthreads_test_thread_pool_join(
     void )
{
	libcerror_error_t *error                     = NULL;
	libcthreads_thread_pool_t *thread_pool       = NULL;
	int result                                   = 0;

#if !defined( WINAPI ) || defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )
	int queued_value                             = 1;
#endif

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )
	libcthreads_thread_pool_t *saved_thread_pool = NULL;
	int gate_held                                = 0;
#endif

	/* Test error cases
	 */
	result = libcthreads_thread_pool_join(
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcthreads_thread_pool_join with a missing thread pool value
	 */
	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if !defined( WINAPI )

	/* Test libcthreads_thread_pool_join with callback function returning -1
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_error_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_pool",
	 thread_pool );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_thread_pool_push(
	          thread_pool,
	          (intptr_t *) &queued_value,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "thread_pool",
	 thread_pool );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* !defined( WINAPI ) */

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )

	/* Test libcthreads_thread_pool_join when worker pop fails
	 */
	cthreads_test_pop_error_ready = 0;

	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_pop_error_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_thread_pool_push(
	          thread_pool,
	          (intptr_t *) &queued_value,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	while( cthreads_test_pop_error_ready == 0 )
	{
#if defined( HAVE_UNISTD_H )
		sleep(
		 0 );
#endif
	}
	while( cthreads_test_pthread_mutex_lock_attempts_before_fail != -1 )
	{
#if defined( HAVE_UNISTD_H )
		sleep(
		 0 );
#endif
	}
	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "thread_pool",
	 thread_pool );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcthreads_thread_pool_join with pthread_mutex_lock failing
	 */
	result = libcthreads_lock_initialize(
	          &cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_lock_grab(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 1;

	result = libcthreads_thread_pool_push(
	          thread_pool,
	          (intptr_t *) &queued_value,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = cthreads_test_thread_pool_wait_for_worker_parking(
	          thread_pool,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	saved_thread_pool                                     = thread_pool;
	cthreads_test_pthread_mutex_lock_attempts_before_fail = 0;

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	if( cthreads_test_pthread_mutex_lock_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_mutex_lock_attempts_before_fail = -1;
		saved_thread_pool                                     = NULL;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "thread_pool",
		 thread_pool );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_thread_pool_join with pthread_cond_wait and pthread_mutex_unlock failing
	 */
	if( saved_thread_pool != NULL )
	{
		result = libcthreads_thread_pool_push(
		          saved_thread_pool,
		          (intptr_t *) &queued_value,
		          &error );

		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		thread_pool                                             = saved_thread_pool;
		cthreads_test_pthread_cond_wait_attempts_before_fail    = 0;
		cthreads_test_pthread_mutex_unlock_attempts_before_fail = 0;

		result = libcthreads_thread_pool_join(
		          &thread_pool,
		          &error );

		if( cthreads_test_pthread_cond_wait_attempts_before_fail != -1 )
		{
			cthreads_test_pthread_cond_wait_attempts_before_fail = -1;
		}
		if( cthreads_test_pthread_mutex_unlock_attempts_before_fail != -1 )
		{
			cthreads_test_pthread_mutex_unlock_attempts_before_fail = -1;
			saved_thread_pool                                       = NULL;
		}
		else
		{
			CTHREADS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CTHREADS_TEST_ASSERT_IS_NULL(
			 "thread_pool",
			 thread_pool );

			CTHREADS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			result = libcthreads_mutex_release(
			          ( (libcthreads_internal_thread_pool_t *) saved_thread_pool )->condition_mutex,
			          &error );

			CTHREADS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CTHREADS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}
	result = libcthreads_lock_release(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 0;

	if( saved_thread_pool != NULL )
	{
		result = libcthreads_thread_pool_join(
		          &saved_thread_pool,
		          &error );

		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libcthreads_lock_free(
	          &cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libcthreads_thread_pool_join with pthread_cond_broadcast failing
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_pthread_cond_broadcast_attempts_before_fail = 0;

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	if( cthreads_test_pthread_cond_broadcast_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_cond_broadcast_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "thread_pool",
		 thread_pool );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_thread_pool_join with pthread_join returning EDEADLK
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_pthread_join_attempts_before_fail = 0;
	cthreads_test_pthread_join_fail_return_value    = EDEADLK;

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	if( cthreads_test_pthread_join_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_join_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "thread_pool",
		 thread_pool );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_thread_pool_join with pthread_join returning EBUSY
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_pthread_join_attempts_before_fail = 0;
	cthreads_test_pthread_join_fail_return_value    = EBUSY;

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	if( cthreads_test_pthread_join_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_join_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "thread_pool",
		 thread_pool );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_thread_pool_join with pthread_cond_destroy failing on full_condition
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_pthread_cond_destroy_attempts_before_fail = 0;

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	if( cthreads_test_pthread_cond_destroy_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_cond_destroy_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "thread_pool",
		 thread_pool );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_thread_pool_join with pthread_cond_destroy failing on empty_condition
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_pthread_cond_destroy_attempts_before_fail = 1;

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	if( cthreads_test_pthread_cond_destroy_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_cond_destroy_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "thread_pool",
		 thread_pool );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_thread_pool_join with pthread_mutex_destroy failing on condition_mutex
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          1,
	          4,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_pthread_mutex_destroy_attempts_before_fail = 0;

	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	if( cthreads_test_pthread_mutex_destroy_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_mutex_destroy_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "thread_pool",
		 thread_pool );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )
	if( gate_held != 0 )
	{
		libcthreads_lock_release(
		 cthreads_test_lock,
		 NULL );
	}
	if( saved_thread_pool != NULL )
	{
		libcthreads_thread_pool_join(
		 &saved_thread_pool,
		 NULL );
	}
#endif
	if( thread_pool != NULL )
	{
		libcthreads_thread_pool_join(
		 &thread_pool,
		 NULL );
	}
	if( cthreads_test_lock != NULL )
	{
		libcthreads_lock_free(
		 &cthreads_test_lock,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcthreads_thread_pool_push function
 * Returns 1 if successful or 0 if not
 */
int cthreads_test_thread_pool_push(
     void )
{
	libcerror_error_t *error                   = NULL;
	libcthreads_thread_pool_t *pool_dedicated1 = NULL;
	libcthreads_thread_pool_t *pool_dedicated2 = NULL;
	libcthreads_thread_pool_t *thread_pool     = NULL;
	int *dedicated_values                      = NULL;
	int *fill_values                           = NULL;
	int *queued_values                         = NULL;
	intptr_t **values_array                    = NULL;
	int gate_held                              = 0;
	int iterator                               = 0;
	int result                                 = 0;

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )
	int fill_index                             = 0;
#endif

	cthreads_test_expected_queued_value = 0;
	cthreads_test_queued_value          = 0;

	queued_values = (int *) memory_allocate(
	                         sizeof( int ) * cthreads_test_number_of_iterations );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "queued_values",
	 queued_values );

	result = libcthreads_lock_initialize(
	          &cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "cthreads_test_lock",
	 cthreads_test_lock );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_thread_pool_create(
	          &thread_pool,
	          NULL,
	          8,
	          cthreads_test_number_of_values,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_pool",
	 thread_pool );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( iterator = 0;
	     iterator < cthreads_test_number_of_iterations;
	     iterator++ )
	{
		queued_values[ iterator ] = ( 98 * iterator ) % 45;

		result = libcthreads_thread_pool_push(
		          thread_pool,
		          (intptr_t *) &( queued_values[ iterator ] ),
		          &error );

		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		cthreads_test_expected_queued_value += queued_values[ iterator ];
	}
	result = libcthreads_thread_pool_join(
	          &thread_pool,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "thread_pool",
	 thread_pool );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcthreads_thread_pool_push(
	          NULL,
	          (intptr_t *) &( queued_values[ 0 ] ),
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	pool_dedicated1 = NULL;

	result = libcthreads_thread_pool_create(
	          &pool_dedicated1,
	          NULL,
	          1,
	          16,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "pool_dedicated1",
	 pool_dedicated1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	dedicated_values = (int *) memory_allocate(
	                            sizeof( int ) * 4 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "dedicated_values",
	 dedicated_values );

	dedicated_values[ 0 ] = 9801;
	dedicated_values[ 1 ] = 9802;
	dedicated_values[ 2 ] = 9803;
	dedicated_values[ 3 ] = 9807;

	/* Grab the lock so that the worker thread cannot process the queued values
	 */
	result = libcthreads_lock_grab(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 1;

	result = libcthreads_thread_pool_push(
	          pool_dedicated1,
	          (intptr_t *) &( dedicated_values[ 0 ] ),
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_expected_queued_value += dedicated_values[ 0 ];

	/* Wait for the worker thread to pop the value, it then parks in the
	 * callback waiting on the gate held by this thread. Having the worker
	 * thread parked in the callback function also protects the modifications
	 * of the pool values array below, otherwise a race with the running
	 * worker thread could cause it to exit and leave the pool without a worker.
	 */
	result = cthreads_test_thread_pool_wait_for_worker_parking(
	          pool_dedicated1,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	values_array = ( (libcthreads_internal_thread_pool_t *) pool_dedicated1 )->values_array;

	( (libcthreads_internal_thread_pool_t *) pool_dedicated1 )->values_array = NULL;

	result = libcthreads_thread_pool_push(
	          pool_dedicated1,
	          (intptr_t *) &( queued_values[ 0 ] ),
	          &error );

	( (libcthreads_internal_thread_pool_t *) pool_dedicated1 )->values_array = values_array;

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcthreads_thread_pool_push(
	          pool_dedicated1,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )

	fill_values = (int *) memory_allocate(
	                       sizeof( int ) * 16 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "fill_values",
	 fill_values );

	while( ( ( (libcthreads_internal_thread_pool_t *) pool_dedicated1 )->number_of_values < ( (libcthreads_internal_thread_pool_t *) pool_dedicated1 )->allocated_number_of_values )
	    && ( fill_index < 16 ) )
	{
		fill_values[ fill_index ] = 8000 + fill_index;

		result = libcthreads_thread_pool_push(
		          pool_dedicated1,
		          (intptr_t *) &( fill_values[ fill_index ] ),
		          &error );

		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		cthreads_test_expected_queued_value += fill_values[ fill_index ];

		fill_index++;
	}
	/* Test libcthreads_thread_pool_push with pthread_mutex_lock failing in libcthreads_mutex_grab
	 */
	cthreads_test_pthread_mutex_lock_attempts_before_fail = 0;

	result = libcthreads_thread_pool_push(
	          pool_dedicated1,
	          (intptr_t *) &( dedicated_values[ 1 ] ),
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "cthreads_test_pthread_mutex_lock_attempts_before_fail",
	 cthreads_test_pthread_mutex_lock_attempts_before_fail,
	 -1 );

	if( cthreads_test_pthread_mutex_lock_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_mutex_lock_attempts_before_fail = -1;
		cthreads_test_expected_queued_value                 += dedicated_values[ 1 ];
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_thread_pool_push with pthread_cond_wait failing in libcthreads_condition_wait
	 */
	cthreads_test_pthread_cond_wait_attempts_before_fail = 0;

	result = libcthreads_thread_pool_push(
	          pool_dedicated1,
	          (intptr_t *) &( dedicated_values[ 2 ] ),
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "cthreads_test_pthread_cond_wait_attempts_before_fail",
	 cthreads_test_pthread_cond_wait_attempts_before_fail,
	 -1 );

	if( cthreads_test_pthread_cond_wait_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_cond_wait_attempts_before_fail = -1;
		cthreads_test_expected_queued_value                 += dedicated_values[ 2 ];
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK ) */

	/* Release the lock so that the worker thread can process the queued values
	 */
	result = libcthreads_lock_release(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 0;

	result = libcthreads_thread_pool_join(
	          &pool_dedicated1,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "pool_dedicated1",
	 pool_dedicated1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )

	pool_dedicated2 = NULL;

	result = libcthreads_thread_pool_create(
	          &pool_dedicated2,
	          NULL,
	          1,
	          16,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "pool_dedicated2",
	 pool_dedicated2 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Grab the lock so that the worker thread cannot process the queued values
	 */
	result = libcthreads_lock_grab(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 1;

	result = libcthreads_thread_pool_push(
	          pool_dedicated2,
	          (intptr_t *) &( dedicated_values[ 3 ] ),
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_expected_queued_value += dedicated_values[ 3 ];

	/* Wait for the worker thread to pop the value, it then parks in the
	 * callback waiting on the gate held by this thread, so that the fail-once
	 * test hooks below cannot be consumed by the worker thread anymore
	 */
	result = cthreads_test_thread_pool_wait_for_worker_parking(
	          pool_dedicated2,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libcthreads_thread_pool_push with pthread_cond_broadcast failing in libcthreads_condition_broadcast
	 */
	cthreads_test_pthread_cond_broadcast_attempts_before_fail = 0;

	result = libcthreads_thread_pool_push(
	          pool_dedicated2,
	          (intptr_t *) &( dedicated_values[ 0 ] ),
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "cthreads_test_pthread_cond_broadcast_attempts_before_fail",
	 cthreads_test_pthread_cond_broadcast_attempts_before_fail,
	 -1 );

	if( cthreads_test_pthread_cond_broadcast_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_cond_broadcast_attempts_before_fail = -1;
		cthreads_test_expected_queued_value                     += dedicated_values[ 0 ];
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		cthreads_test_expected_queued_value += dedicated_values[ 0 ];
	}
	/* Test libcthreads_thread_pool_push with pthread_mutex_unlock failing in libcthreads_mutex_release
	 */
	cthreads_test_pthread_mutex_unlock_attempts_before_fail = 0;

	result = libcthreads_thread_pool_push(
	          pool_dedicated2,
	          (intptr_t *) &( dedicated_values[ 1 ] ),
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "cthreads_test_pthread_mutex_unlock_attempts_before_fail",
	 cthreads_test_pthread_mutex_unlock_attempts_before_fail,
	 -1 );

	if( cthreads_test_pthread_mutex_unlock_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_mutex_unlock_attempts_before_fail = -1;
		cthreads_test_expected_queued_value                    += dedicated_values[ 1 ];
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		cthreads_test_expected_queued_value += dedicated_values[ 1 ];

		/* Manually release the mutex otherwise libcthreads_thread_pool_join will fail
		 */
		result = libcthreads_mutex_release(
		          ( (libcthreads_internal_thread_pool_t *) pool_dedicated2 )->condition_mutex,
		          &error );

		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Release the lock so that the worker thread can process the queued values
	 */
	result = libcthreads_lock_release(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 0;

	result = libcthreads_thread_pool_join(
	          &pool_dedicated2,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "pool_dedicated2",
	 pool_dedicated2 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK ) */

	result = ( cthreads_test_queued_value == cthreads_test_expected_queued_value );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = libcthreads_lock_free(
	          &cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "cthreads_test_lock",
	 cthreads_test_lock );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( fill_values != NULL )
	{
		memory_free(
		 fill_values );

		fill_values = NULL;
	}
	memory_free(
	 dedicated_values );

	dedicated_values = NULL;

	memory_free(
	 queued_values );

	queued_values = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stderr );

		libcerror_error_free(
		 &error );
	}
	if( gate_held != 0 )
	{
		libcthreads_lock_release(
		 cthreads_test_lock,
		 NULL );
	}
	if( pool_dedicated1 != NULL )
	{
		libcthreads_thread_pool_join(
		 &pool_dedicated1,
		 NULL );
	}
	if( pool_dedicated2 != NULL )
	{
		libcthreads_thread_pool_join(
		 &pool_dedicated2,
		 NULL );
	}
	if( thread_pool != NULL )
	{
		libcthreads_thread_pool_join(
		 &thread_pool,
		 NULL );
	}
	if( cthreads_test_lock != NULL )
	{
		libcthreads_lock_release(
		 cthreads_test_lock,
		 NULL );
		libcthreads_lock_free(
		 &cthreads_test_lock,
		 NULL );
	}
	if( queued_values != NULL )
	{
		memory_free(
		 queued_values );
	}
	if( fill_values != NULL )
	{
		memory_free(
		 fill_values );
	}
	if( dedicated_values != NULL )
	{
		memory_free(
		 dedicated_values );
	}
	return( 0 );
}

/* The thread pool value compare function
 * Returns LIBCTHREADS_COMPARE_LESS, LIBCTHREADS_COMPARE_EQUAL or LIBCTHREADS_COMPARE_GREATER if successful or -1 on error
 */
int cthreads_test_thread_pool_value_compare_function(
     int *first_value,
     int *second_value,
     libcthreads_error_t **error )
{
	static char *function = "cthreads_test_thread_pool_value_compare_function";

	if( first_value == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid first value.",
		 function );

		return( -1 );
	}
	if( second_value == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid second value.",
		 function );

		return( -1 );
	}
	if( *first_value < *second_value )
	{
		return( LIBCTHREADS_COMPARE_LESS );
	}
	else if( *first_value > *second_value )
	{
		return( LIBCTHREADS_COMPARE_GREATER );
	}
	return( LIBCTHREADS_COMPARE_EQUAL );
}

/* The thread pool value compare function that returns -1
 * Returns -1 on error
 */
int cthreads_test_thread_pool_error_value_compare_function(
     int *first_value CTHREADS_TEST_ATTRIBUTE_UNUSED,
     int *second_value CTHREADS_TEST_ATTRIBUTE_UNUSED,
     libcthreads_error_t **error CTHREADS_TEST_ATTRIBUTE_UNUSED )
{
	CTHREADS_TEST_UNREFERENCED_PARAMETER( first_value )
	CTHREADS_TEST_UNREFERENCED_PARAMETER( second_value )
	CTHREADS_TEST_UNREFERENCED_PARAMETER( error )

	return( -1 );
}

/* The thread pool value compare function that returns an unsupported value
 * Returns an unsupported value
 */
int cthreads_test_thread_pool_unsupported_value_compare_function(
     int *first_value CTHREADS_TEST_ATTRIBUTE_UNUSED,
     int *second_value CTHREADS_TEST_ATTRIBUTE_UNUSED,
     libcthreads_error_t **error CTHREADS_TEST_ATTRIBUTE_UNUSED )
{
	CTHREADS_TEST_UNREFERENCED_PARAMETER( first_value )
	CTHREADS_TEST_UNREFERENCED_PARAMETER( second_value )
	CTHREADS_TEST_UNREFERENCED_PARAMETER( error )

	return( 42 );
}

/* Tests the libcthreads_thread_pool_push_sorted function
 * Returns 1 if successful or 0 if not
 */
int cthreads_test_thread_pool_push_sorted(
     void )
{
	libcerror_error_t *error                = NULL;
	libcthreads_thread_pool_t *thread_pool1 = NULL;
	libcthreads_thread_pool_t *thread_pool2 = NULL;
	libcthreads_thread_pool_t *thread_pool3 = NULL;
	int *fill_values                        = NULL;
	int *sorted_values                      = NULL;
	intptr_t **values_array                 = NULL;
	int fill_index                          = 0;
	int gate_held                           = 0;
	int result                              = 0;

	/* Initialize test
	 */
	if( cthreads_test_lock == NULL )
	{
		result = libcthreads_lock_initialize(
		          &cthreads_test_lock,
		          &error );

		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "cthreads_test_lock",
		 cthreads_test_lock );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	sorted_values = (int *) memory_allocate(
	                         sizeof( int ) * 4 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "sorted_values",
	 sorted_values );

	sorted_values[ 0 ] = 100;
	sorted_values[ 1 ] = 200;
	sorted_values[ 2 ] = 300;
	sorted_values[ 3 ] = 400;

	/* Test sorted insertion with shift and circular buffer wrap-around
	 */
	result = libcthreads_thread_pool_create(
	          &thread_pool3,
	          NULL,
	          1,
	          3,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_pool3",
	 thread_pool3 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_lock_grab(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 1;

	/* Push first value so worker pops it and advances pop_index and push_index to 1
	 */
	result = libcthreads_thread_pool_push_sorted(
	          thread_pool3,
	          (intptr_t *) &( sorted_values[ 3 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = cthreads_test_thread_pool_wait_for_worker_parking(
	          thread_pool3,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Push 200 (index 1 -> push_index 2), then 300 (index 2 -> push_index wraps to 0),
	 * then 100 (compares LESS than 200, shifting across previous_push_index wrap)
	 */
	result = libcthreads_thread_pool_push_sorted(
	          thread_pool3,
	          (intptr_t *) &( sorted_values[ 1 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool3,
	          (intptr_t *) &( sorted_values[ 2 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool3,
	          (intptr_t *) &( sorted_values[ 0 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcthreads_lock_release(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 0;

	result = libcthreads_thread_pool_join(
	          &thread_pool3,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "thread_pool3",
	 thread_pool3 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	thread_pool1 = NULL;

	result = libcthreads_thread_pool_create(
	          &thread_pool1,
	          NULL,
	          1,
	          16,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_pool1",
	 thread_pool1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Grab the lock so that the worker thread cannot process the queued values
	 */
	result = libcthreads_lock_grab(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 1;

	/* Test regular cases
	 */
	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 0 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_expected_queued_value += sorted_values[ 0 ];

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 1 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          LIBCTHREADS_SORT_FLAG_UNIQUE_VALUES,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_expected_queued_value += sorted_values[ 1 ];

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 2 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          LIBCTHREADS_SORT_FLAG_UNIQUE_VALUES,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_expected_queued_value += sorted_values[ 2 ];

	/* Test with a duplicate value and LIBCTHREADS_SORT_FLAG_UNIQUE_VALUES set
	 */
	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 2 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          LIBCTHREADS_SORT_FLAG_UNIQUE_VALUES,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with a duplicate value and LIBCTHREADS_SORT_FLAG_NON_UNIQUE_VALUES set
	 */
	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 2 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_expected_queued_value += sorted_values[ 2 ];

	/* Wait for the worker thread to pop the first value, it then parks in the
	 * callback waiting on the gate held by this thread, so that the fill loop
	 * below fills the queue to capacity deterministically
	 */
	result = cthreads_test_thread_pool_wait_for_worker_parking(
	          thread_pool1,
	          3,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Fill the queue
	 */
	fill_values = (int *) memory_allocate(
	                       sizeof( int ) * 16 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "fill_values",
	 fill_values );

	while( ( ( (libcthreads_internal_thread_pool_t *) thread_pool1 )->number_of_values < ( (libcthreads_internal_thread_pool_t *) thread_pool1 )->allocated_number_of_values )
	    && ( fill_index < 16 ) )
	{
		fill_values[ fill_index ] = 9000 + fill_index;

		result = libcthreads_thread_pool_push_sorted(
		          thread_pool1,
		          (intptr_t *) &( fill_values[ fill_index ] ),
		          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
		          LIBCTHREADS_SORT_FLAG_UNIQUE_VALUES,
		          &error );

		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		cthreads_test_expected_queued_value += fill_values[ fill_index ];

		fill_index++;
	}
	/* Test error cases
	 */
	result = libcthreads_thread_pool_push_sorted(
	          NULL,
	          (intptr_t *) &( sorted_values[ 0 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	values_array = ( (libcthreads_internal_thread_pool_t *) thread_pool1 )->values_array;

	( (libcthreads_internal_thread_pool_t *) thread_pool1 )->values_array = NULL;

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 0 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	( (libcthreads_internal_thread_pool_t *) thread_pool1 )->values_array = values_array;

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 0 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) NULL,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 0 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0xff,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )

	/* Test libcthreads_thread_pool_push_sorted with pthread_mutex_lock failing in libcthreads_mutex_grab
	 */
	cthreads_test_pthread_mutex_lock_attempts_before_fail = 0;

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 3 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "cthreads_test_pthread_mutex_lock_attempts_before_fail",
	 cthreads_test_pthread_mutex_lock_attempts_before_fail,
	 -1 );

	if( cthreads_test_pthread_mutex_lock_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_mutex_lock_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcthreads_thread_pool_push_sorted with pthread_cond_wait failing in libcthreads_condition_wait
	 */
	cthreads_test_pthread_cond_wait_attempts_before_fail = 0;

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool1,
	          (intptr_t *) &( sorted_values[ 3 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "cthreads_test_pthread_cond_wait_attempts_before_fail",
	 cthreads_test_pthread_cond_wait_attempts_before_fail,
	 -1 );

	if( cthreads_test_pthread_cond_wait_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_cond_wait_attempts_before_fail = -1;
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK ) */

	/* Release the lock so that the worker thread can process the queued values
	 */
	result = libcthreads_lock_release(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 0;

	result = libcthreads_thread_pool_join(
	          &thread_pool1,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "thread_pool1",
	 thread_pool1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	thread_pool2 = NULL;

	result = libcthreads_thread_pool_create(
	          &thread_pool2,
	          NULL,
	          1,
	          16,
	          &cthreads_test_thread_pool_callback_function,
	          NULL,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_pool2",
	 thread_pool2 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Grab the lock so that the worker thread cannot process the queued values
	 */
	result = libcthreads_lock_grab(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 1;

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool2,
	          (intptr_t *) &( sorted_values[ 0 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_expected_queued_value += sorted_values[ 0 ];

	/* Queue a second value so that at least one value remains in the pool queue.
	 * The worker thread may have popped the first value already, in which case it is
	 * blocked in the test callback function while the test lock is held. The value
	 * compare function is only invoked by libcthreads_thread_pool_push_sorted when
	 * the pool queue is not empty, otherwise the error injection test cases below
	 * will not run the value compare function and will return 1 instead of -1.
	 */
	result = libcthreads_thread_pool_push_sorted(
	          thread_pool2,
	          (intptr_t *) &( sorted_values[ 1 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cthreads_test_expected_queued_value += sorted_values[ 1 ];

	/* Wait for the worker thread to pop one of the two queued values, it then
	 * parks in the callback waiting on the gate held by this thread, so that
	 * the fail-once test hooks below cannot be consumed by the worker thread
	 * anymore, and at least one value remains in the pool queue
	 */
	result = cthreads_test_thread_pool_wait_for_worker_parking(
	          thread_pool2,
	          1,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libcthreads_thread_pool_push_sorted with an error return value from the value compare function
	 */
	result = libcthreads_thread_pool_push_sorted(
	          thread_pool2,
	          (intptr_t *) &( sorted_values[ 2 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_error_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcthreads_thread_pool_push_sorted with an unsupported return value from the value compare function
	 */
	result = libcthreads_thread_pool_push_sorted(
	          thread_pool2,
	          (intptr_t *) &( sorted_values[ 3 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_unsupported_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CTHREADS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK )

	/* Test libcthreads_thread_pool_push_sorted with pthread_cond_broadcast failing in libcthreads_condition_broadcast
	 */
	cthreads_test_pthread_cond_broadcast_attempts_before_fail = 0;

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool2,
	          (intptr_t *) &( sorted_values[ 3 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          0,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "cthreads_test_pthread_cond_broadcast_attempts_before_fail",
	 cthreads_test_pthread_cond_broadcast_attempts_before_fail,
	 -1 );

	if( cthreads_test_pthread_cond_broadcast_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_cond_broadcast_attempts_before_fail = -1;
		cthreads_test_expected_queued_value                     += sorted_values[ 3 ];
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		cthreads_test_expected_queued_value += sorted_values[ 3 ];
	}
	/* Test libcthreads_thread_pool_push_sorted with pthread_mutex_unlock failing in libcthreads_mutex_release
	 */
	cthreads_test_pthread_mutex_unlock_attempts_before_fail = 0;

	result = libcthreads_thread_pool_push_sorted(
	          thread_pool2,
	          (intptr_t *) &( sorted_values[ 3 ] ),
	          (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &cthreads_test_thread_pool_value_compare_function,
	          LIBCTHREADS_SORT_FLAG_NON_UNIQUE_VALUES,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "cthreads_test_pthread_mutex_unlock_attempts_before_fail",
	 cthreads_test_pthread_mutex_unlock_attempts_before_fail,
	 -1 );

	if( cthreads_test_pthread_mutex_unlock_attempts_before_fail != -1 )
	{
		cthreads_test_pthread_mutex_unlock_attempts_before_fail = -1;
		cthreads_test_expected_queued_value                    += sorted_values[ 3 ];
	}
	else
	{
		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CTHREADS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		cthreads_test_expected_queued_value += sorted_values[ 3 ];

		/* Manually release the mutex otherwise libcthreads_thread_pool_join will fail
		 */
		result = libcthreads_mutex_release(
		          ( (libcthreads_internal_thread_pool_t *) thread_pool2 )->condition_mutex,
		          &error );

		CTHREADS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CTHREADS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( HAVE_CTHREADS_TEST_FUNCTION_HOOK ) */

	/* Release the lock so that the worker thread can process the queued values
	 */
	result = libcthreads_lock_release(
	          cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	gate_held = 0;

	result = libcthreads_thread_pool_join(
	          &thread_pool2,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "thread_pool2",
	 thread_pool2 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	memory_free(
	 fill_values );

	fill_values = NULL;

	memory_free(
	 sorted_values );

	sorted_values = NULL;

	result = libcthreads_lock_free(
	          &cthreads_test_lock,
	          &error );

	CTHREADS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "cthreads_test_lock",
	 cthreads_test_lock );

	CTHREADS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stderr );

		libcerror_error_free(
		 &error );
	}
	if( gate_held != 0 )
	{
		libcthreads_lock_release(
		 cthreads_test_lock,
		 NULL );
	}
	if( thread_pool1 != NULL )
	{
		libcthreads_thread_pool_join(
		 &thread_pool1,
		 NULL );
	}
	if( thread_pool2 != NULL )
	{
		libcthreads_thread_pool_join(
		 &thread_pool2,
		 NULL );
	}
	if( thread_pool3 != NULL )
	{
		libcthreads_thread_pool_join(
		 &thread_pool3,
		 NULL );
	}
	if( fill_values != NULL )
	{
		memory_free(
		 fill_values );
	}
	if( sorted_values != NULL )
	{
		memory_free(
		 sorted_values );
	}
	if( cthreads_test_lock != NULL )
	{
		libcthreads_lock_free(
		 &cthreads_test_lock,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc CTHREADS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] CTHREADS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc CTHREADS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] CTHREADS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	CTHREADS_TEST_UNREFERENCED_PARAMETER( argc )
	CTHREADS_TEST_UNREFERENCED_PARAMETER( argv )

	CTHREADS_TEST_RUN(
	 "libcthreads_thread_pool_create",
	 cthreads_test_thread_pool_create );

#if defined( __GNUC__ ) && !defined( LIBCTHREADS_DLL_IMPORT )

	CTHREADS_TEST_RUN(
	 "libcthreads_internal_thread_pool_pop",
	 cthreads_test_internal_thread_pool_pop );

#endif /* defined( __GNUC__ ) && !defined( LIBCTHREADS_DLL_IMPORT ) */

	CTHREADS_TEST_RUN(
	 "libcthreads_thread_pool_join",
	 cthreads_test_thread_pool_join );

	CTHREADS_TEST_RUN(
	 "libcthreads_thread_pool_push",
	 cthreads_test_thread_pool_push );

	CTHREADS_TEST_RUN(
	 "libcthreads_thread_pool_push_sorted",
	 cthreads_test_thread_pool_push_sorted );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
