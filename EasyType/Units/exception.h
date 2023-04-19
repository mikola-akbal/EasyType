#pragma once




class exception
{
	public: const wchar_t * message;

	public: exception(const wchar_t * message)
	{
		this->message = message;
	}
};
