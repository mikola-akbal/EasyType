.model flat

INCLUDE units\cpuid\x86\cpuid.inc

; uint64 random_residue_wrapped();
EXTERN _random_residue_wrapped: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; uint64 random();
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC _random
	_random PROC

	;********** RDRAND ********************************************************************

		; if(!cpuid_rdrand) jump to residue
		mov al, byte ptr _cpuid_rdrand
		test al, al
		jz residue

	;********** EAX ***********************************************************************

	rdrand_eax:

			; eax = rdrand()
			rdrand eax
			; if(CF == 1) jump to rdrand_edx - value is OK
			jc rdrand_edx

			; if(CF == 0) - value is not returned because of one of three reasons:
			; 1) failures in the random number generator circuitry;
			; 2) statistically anomalous data occurring by chance;
			; 3) exceeding the rate of the random number generator under heavy load.
			; In these cases we do limited number of repeats

			; count_register = 10
			mov ecx, 10

	rdrand_eax_cycle:

			; eax = rdrand()
			rdrand eax
			; if(CF == 1) jump to rdrand_edx - value is OK
			jc rdrand_edx
			; jump to rdrand_eax_cycle while(--ecx)
			loop rdrand_eax_cycle

		; Cycle was unsuccessful - jump to residue
		jmp residue

	;********** EDX ***********************************************************************

	rdrand_edx:

		; edx = rdrand()
		rdrand edx
		; if(CF == 1) jump to exit - both values are OK
		jc exit

			; count_register = 10
			mov ecx, 10

	rdrand_edx_cycle:

			; edx = rdrand()
			rdrand edx
			; if(CF == 1) jump to exit - both values are OK
			jc exit
			; jump to rdrand_edx_cycle while(--ecx)
			loop rdrand_edx_cycle

		; Cycle was unsuccessful - continue with residue

	;********** RESIDUE *******************************************************************

	residue:

		; edx:eax = random_residue();
		call _random_residue_wrapped

	exit:

		ret

	_random ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






