_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;---------------------------------------------------------------------------------------------------------------------------------
; extern "C"
; byte *
; Memory_Search
; (
;     readonly byte * readonly Область_Поиска,
;     readonly uint Длина_Области_Поиска,
;     readonly byte * readonly Искомое,
;     readonly uint Длина_Искомого
; )
;---------------------------------------------------------------------------------------------------------------------------------
	PUBLIC Memory_Search
	Memory_Search PROC

				; Назначаем алиасы для аргументов
				Oblast_Poiska TEXTEQU <rcx>
				Dlina_Oblasti_Poiska TEXTEQU <rdx>
				Iskomoe TEXTEQU <r8>
				Dlina_Iskomogo TEXTEQU <r9>

		; Сохранить неизменяемые регистры
		push rsi
		push rdi

		; Если длина искомого равна 0,
		; считаем, что найдено в начале области поиска
		; 
		; if (Длина_Искомого == 0) return (byte *)Область_Поиска;
		test Dlina_Iskomogo, Dlina_Iskomogo
		jnz Sleduusaya_Proverka

			; Длина_Искомого == 0

			; Результат = Oblast_Poiska
			mov rax, Oblast_Poiska
			jmp Exit

	Sleduusaya_Proverka:

		; if (Dlina_Oblasti_Poiska < Dlina_Iskomogo) return null;
		cmp Dlina_Oblasti_Poiska, Dlina_Iskomogo
		jb Null

				; rdx - переназначить для "Posledniy_Ukazatel"
				Dlina_Oblasti_Poiska TEXTEQU <undef>
				Posledniy_Ukazatel TEXTEQU <rdx>

		; readonly byte * readonly Posledniy_Ukazatel = Oblast_Poiska + Dlina_Oblasti_Poiska - Dlina_Iskomogo;
		sub Posledniy_Ukazatel, Dlina_Iskomogo
		add Posledniy_Ukazatel, Oblast_Poiska

				; r10 - назначить для "Kolicestvo_Segmentov"
				Kolicestvo_Segmentov TEXTEQU <r10>

				; r11 - назначить для "Ostatok"
				Ostatok TEXTEQU <r11>

		; readonly uint Kolicestvo_Segmentov = Dlina_Iskomogo / length(uint);
		mov Kolicestvo_Segmentov, Dlina_Iskomogo
		shr Kolicestvo_Segmentov, 3

		; readonly uint Ostatok = Dlina_Iskomogo % length(uint);
		mov Ostatok, Dlina_Iskomogo
		and Ostatok, 7

		; Dlina_Iskomogo = Oblast_Poiska (перед переназначением)
		mov Dlina_Iskomogo, Oblast_Poiska

				; r9 - переназначить для "Tekusiy_Ukazatel"
				Dlina_Iskomogo TEXTEQU <undef>
				Oblast_Poiska TEXTEQU <undef>
				Tekusiy_Ukazatel TEXTEQU <r9>

	;************************* Цикл поиска *****************************

			; for(; Tekusiy_Ukazatel <= Posledniy_Ukazatel; Tekusiy_Ukazatel++){

	Search_Cycle:

					; rsi - назначить для "Source"
					Source TEXTEQU <rsi>

					; rdi - назначить для "Destination"
					Destination TEXTEQU <rdi>

			; Source = Iskomoe
			mov Source, Iskomoe

			; Destination = Tekusiy_Ukazatel
			mov Destination, Tekusiy_Ukazatel

					; rcx - назначить для "Counter" в REP
					Counter TEXTEQU <rcx>

			; Counter = Kolicestvo_Segmentov
			mov Counter, Kolicestvo_Segmentov

			; Установить Zero Flag в 0 - для случая (Kolicestvo_Segmentov == 0) - cmpsq не исполняется в этом случае
			xor rax, rax

			; Повторить "cmpsq" Kolicestvo_Segmentov раз пока сегменты равны
			repe cmpsq

			; if (найден неравный сегмент) goto Continue;
			jne Continue

			; Counter = Ostatok
			mov Counter, Ostatok

			; Повторить "cmpsb" Ostatok раз пока байты равны
			repe cmpsb

			; if (найден неравный байт) goto Continue;
			jne Continue

			; Результат = Tekusiy_Ukazatel
			mov rax, Tekusiy_Ukazatel
			jmp Exit

	Continue:

			; Tekusiy_Ukazatel++
			inc Tekusiy_Ukazatel

			; if (Tekusiy_Ukazatel <= Posledniy_Ukazatel) goto Search_Cycle
			cmp Tekusiy_Ukazatel, Posledniy_Ukazatel
			jbe Search_Cycle

	;********************** Цикл поиска - конец **************************

	Null:

		; Результат = null
		xor rax, rax

	Exit:

		; Восстановить неизменяемые регистры
		pop rdi
		pop rsi

		ret

	Memory_Search ENDP
;---------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






