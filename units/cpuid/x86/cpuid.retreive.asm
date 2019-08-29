.model flat

INCLUDE cpuid.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc cpuid_retreive();
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC _cpuid_retreive
	_cpuid_retreive PROC

		; save non-volatile register - used by "cpuid"
		push ebx

		; push EFLAGS to the stack
		pushfd
		; ecx (initial_eflags) = pop EFLAGS from the stack to ecx
		pop ecx

		; eax = initial_eflags
		mov eax, ecx
		; eax |= 32 bits with 21 bit (ID) set only (0x200000 == b10.0000.0000.0000.0000.0000)
		or eax, 200000h
		; push eax to stack
		push eax
		; pop it from stack to EFLAGS
		popfd
		; push EFLAGS to the stack
		pushfd
		; pop EFLAGS back from the stack to eax
		pop eax
		; if(bit 21 (ID) is not set - we can not set it) goto restore_eflags (and consequent exit, because flag "cpuid_supported" is not set)
		test eax, 200000h
		jz restore_eflags

		; eax &= 32 bits with 21 bit (ID) reset only
		and eax, 0FFDFFFFFh
		; push eax to stack
		push eax
		; pop it from stack to EFLAGS
		popfd
		; push EFLAGS to the stack
		pushfd
		; pop EFLAGS back from the stack to eax
		pop eax
		; if(bit 21 (ID) is set - we can not reset it) goto restore_eflags (and consequent exit, because flag "cpuid_supported" is not set)
		test eax, 200000h
		jnz restore_eflags

			; else - we can set and reset bit 21 (ID) in EFLAGS, that means that processor supports instruction CPUID

			; set flag "cpuid_supported"
			mov byte ptr _cpuid_supported, 1

	restore_eflags:

		; push initial_eflags to the stack
		push ecx
		; pop initial_eflags to the EFLAGS
		popfd

		; if(!cpuid_supported) goto exit
		mov al, byte ptr _cpuid_supported
		test al, al
		jz exit

		;*********************************************************************************

		; cpuid(eax = 0) (result in eax - Maximum Input Value for Basic CPUID Information)
		xor eax, eax
		cpuid

		; if(maximum_input_value < 1) goto exit
		cmp eax, 1
		jb exit

		; cpuid(eax = 1) (result in ecx, edx - Feature Information)
		mov eax, 1
		cpuid

		; if(ecx[bit 25] (AESNI) is set) set flag "cpuid_aes"
		test ecx, 02000000h
		setnz byte ptr _cpuid_aes

		; if(edx[bit 4] (TSC) is set) set flag "cpuid_tsc"
		test edx, 00000010h
		setnz byte ptr _cpuid_tsc

		; if(edx[bit 25] (SSE) is set) set flag "cpuid_sse"
		test edx, 02000000h
		setnz byte ptr _cpuid_sse

		; if(edx[bit 26] (SSE2) is set) set flag "cpuid_sse2"
		test edx, 04000000h
		setnz byte ptr _cpuid_sse2

		; if(ecx[bit 30] (RDRAND) is set) set flag "cpuid_rdrand"
		test ecx, 40000000h
		setnz byte ptr _cpuid_rdrand

		; if(ecx[bit 23] (POPCNT) is set) set flag "cpuid_popcnt"
		test ecx, 00800000h
		setnz byte ptr _cpuid_popcnt

		; if(ecx[bit 28] (AVX) is set) set flag "cpuid_avx"
		test ecx, 10000000h
		setnz byte ptr _cpuid_avx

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

		; if(ebx[bit 29] (SHA) is set) set flag "cpuid_sha"
		test ebx, 20000000h
		setnz byte ptr _cpuid_sha

		; if(ebx[bit 3] (BMI1) is set) set flag "cpuid_bmi1"
		test ebx, 00000008h
		setnz byte ptr _cpuid_bmi1

		; if(ebx[bit 8] (BMI2) is set) set flag "cpuid_bmi2"
		test ebx, 00000100h
		setnz byte ptr _cpuid_bmi2

		; if(ebx[bit 16] (AVX512F) is set) set flag "cpuid_avx512f"
		test ebx, 00010000h
		setnz byte ptr _cpuid_avx512f

		;*********************************************************************************

	exit:

		; restore non-volatile register - used by "cpuid"
		pop ebx

		ret

	_cpuid_retreive ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






