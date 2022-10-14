#pragma once

class Исключение
{
	public: const wchar_t * Сообщение;

	public: Исключение(const wchar_t * Сообщение)
	{
		this->Сообщение = Сообщение;
	}
};
