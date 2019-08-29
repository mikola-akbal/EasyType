.model flat

INCLUDE units\cpuid\x86\cpuid.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; uint64 time_stamp_counter();
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC _time_stamp_counter
	_time_stamp_counter PROC

		; if(Time Stamp Counter is not present in this processor) goto no_rdtsc
		mov al, byte ptr _cpuid_tsc
		test al, al
		jz no_rdtsc

			; The time stamp disable (TSD) flag in register CR4 restricts the use of the RDTSC instruction as follows.
			; When the flag is clear, the RDTSC instruction can be executed at any privilege level; when the flag is set,
			; the instruction can only be executed at privilege level 0.
			;
			; MOV r64, CR4 - This instruction can be executed only when the current privilege level is 0.

			; edx:eax = time stamp counter 64-bit MSR
			rdtsc
			; return value of type uint64: eax - low 32 bits, edx - high 32 bits
			ret

	no_rdtsc:

		; time_stamp = 0
		xor eax, eax
		xor edx, edx
		ret

	_time_stamp_counter ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






