#include "fbcunit.bi"

'' darwin: THREADCREATE without a stack size took PTHREAD_STACK_MIN of darwin
'' (8 KB on x86_64, 16 KB on arm64) as the stack size, so a thread with big
'' local variables crashed. The default is now 8 MiB.

#if defined( __FB_DARWIN__ )

extern "C"
	declare function pthread_self() as any ptr
	declare function pthread_get_stacksize_np( byval thread as any ptr ) as uinteger
end extern

SUITE( fbc_tests.threads.darwin_stack )

	const BUFF_SIZE = 1024 * 1024

	dim shared as longint result

	private sub bigLocals( byval p as any ptr )
		'' 1 MB on the stack of the thread
		dim as ubyte buff(0 to BUFF_SIZE - 1)
		dim as longint sum = 0

		for i as integer = 0 to BUFF_SIZE - 1 step 4096
			buff(i) = (i \ 4096) and 255
		next
		for i as integer = 0 to BUFF_SIZE - 1 step 4096
			sum += buff(i)
		next

		result = sum
	end sub

	TEST( defaultStackSize )
		dim as longint expected = 0
		for i as integer = 0 to BUFF_SIZE - 1 step 4096
			expected += (i \ 4096) and 255
		next

		result = -1
		dim as any ptr t = threadcreate( @bigLocals )
		CU_ASSERT( t <> 0 )
		if( t ) then
			threadwait( t )
		end if
		CU_ASSERT_EQUAL( result, expected )
	END_TEST

	private sub readStackSize( byval result as any ptr )
		*cptr( uinteger ptr, result ) = pthread_get_stacksize_np( pthread_self() )
	end sub

	TEST( explicitStackSize )
		const requested = 2 * 1024 * 1024
		dim as uinteger actual = 0
		dim as any ptr t = threadcreate( @readStackSize, @actual, requested )
		CU_ASSERT( t <> 0 )
		if( t ) then
			threadwait( t )
			'' Darwin may include pthread bookkeeping in the reported size.
			CU_ASSERT( actual >= requested )
			CU_ASSERT( actual < 8 * 1024 * 1024 )
		end if
	END_TEST

END_SUITE

#endif
