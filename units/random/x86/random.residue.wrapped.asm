.model flat

; uint64 random_residue();
EXTERN _random_residue: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; uint64 random_residue_wrapped();
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC _random_residue_wrapped
	_random_residue_wrapped PROC

		; save ebp and esp
		push ebp
		mov ebp, esp

		; align esp to 16 bytes boundary
		and esp, not 15

		; edx:eax = random_residue();
		call _random_residue

		; restore ebp and esp
		mov esp, ebp
		pop ebp

		ret

	_random_residue_wrapped ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






