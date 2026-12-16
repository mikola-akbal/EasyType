INCLUDE Cpuid.amd64.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc Cpuid_Get();
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC Cpuid_Get
	Cpuid_Get PROC

		; save non-volatile register - used by "cpuid"
		push rbx

		; push RFLAGS to the stack
		pushfq
		; r8 (initial_rflags) = pop RFLAGS from the stack to r8
		pop r8

		; rax = initial_rflags
		mov rax, r8
		; rax |= 64 bits with 21 bit (ID) set only (0x200000 == b10.0000.0000.0000.0000.0000)
		or rax, 200000h
		; push rax to stack
		push rax
		; pop it from stack to RFLAGS
		popfq
		; push RFLAGS to the stack
		pushfq
		; pop RFLAGS back from the stack to rax
		pop rax
		; if(bit 21 (ID) is not set - we can not set it) goto restore_rflags (and consequent exit, because flag "Cpuid_Supported" is not set)
		test rax, 200000h
		jz restore_rflags

		; rax &= 64 bits with 21 bit (ID) reset only
		and rax, 0FFFFFFFFFFDFFFFFh
		; push rax to stack
		push rax
		; pop it from stack to RFLAGS
		popfq
		; push RFLAGS to the stack
		pushfq
		; pop RFLAGS back from the stack to rax
		pop rax
		; if(bit 21 (ID) is set - we can not reset it) goto restore_rflags (and consequent exit, because flag "Cpuid_Supported" is not set)
		test rax, 200000h
		jnz restore_rflags

			; else - we can set and reset bit 21 (ID) in EFLAGS, that means that processor supports instruction CPUID

			; set flag "Cpuid_Supported"
			mov byte ptr Cpuid_Supported, 1

	restore_rflags:

		; push initial_rflags to the stack
		push r8
		; pop initial_rflags to the RFLAGS
		popfq

		; if(!Cpuid_Supported) goto exit
		mov al, byte ptr Cpuid_Supported
		test al, al
		jz exit

		;*********************************************************************************

		; cpuid(eax = 0) (result in eax - Maximum Input Value for Basic CPUID Information)
		xor eax, eax
		cpuid

		; if(maximum_input_value < 1) goto exit
		cmp eax, 1
		jb exit

		; cpuid(eax = 1) (result in eax, ebx, ecx, edx)
		mov eax, 1
		cpuid

		; if(ecx[bit 25] (AESNI) is set) set flag "Cpuid_Aes"
		test ecx, 02000000h
		setnz byte ptr Cpuid_Aes

		; if(edx[bit 4] (TSC) is set) set flag "Cpuid_Tsc"
		test edx, 00000010h
		setnz byte ptr Cpuid_Tsc

		; if(edx[bit 25] (SSE) is set) set flag "Cpuid_Sse"
		test edx, 02000000h
		setnz byte ptr Cpuid_Sse

		; if(edx[bit 26] (SSE2) is set) set flag "Cpuid_Sse2"
		test edx, 04000000h
		setnz byte ptr Cpuid_Sse2

		; if(ecx[bit 30] (RDRAND) is set) set flag "Cpuid_Rdrand"
		test ecx, 40000000h
		setnz byte ptr Cpuid_Rdrand

		; if(ecx[bit 23] (POPCNT) is set) set flag "Cpuid_Popcnt"
		test ecx, 00800000h
		setnz byte ptr Cpuid_Popcnt

		; if(ecx[bit 28] (AVX) is set) set flag "Cpuid_Avx"
		test ecx, 10000000h
		setnz byte ptr Cpuid_Avx

		;*********************************************************************************

		; cpuid(eax = 0) (result in eax - Maximum Input Value for Basic CPUID Information)
		xor eax, eax
		cpuid

		; if(maximum_input_value < 7) goto exit
		cmp eax, 7
		jb exit

		; cpuid(eax = 7) (result in eax, ebx, ecx, edx)
		mov eax, 7
		; sub-leaf = 0
		xor ecx, ecx
		cpuid

		; if(ebx[bit 29] (SHA) is set) set flag "Cpuid_Sha"
		test ebx, 20000000h
		setnz byte ptr Cpuid_Sha

		; if(ebx[bit 3] (BMI1) is set) set flag "Cpuid_Bmi1"
		test ebx, 00000008h
		setnz byte ptr Cpuid_Bmi1

		; if(ebx[bit 8] (BMI2) is set) set flag "Cpuid_Bmi2"
		test ebx, 00000100h
		setnz byte ptr Cpuid_Bmi2

		; if(ebx[bit 16] (AVX512F) is set) set flag "Cpuid_Avx512f"
		test ebx, 00010000h
		setnz byte ptr Cpuid_Avx512f

		;*********************************************************************************

	exit:

		; restore non-volatile register - used by "cpuid"
		pop rbx

		ret

	Cpuid_Get ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END
