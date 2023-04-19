#pragma once




#include ".\Generic.h"




/// <summary>
/// Занимает мьютекс единственного экземпляра приложения на компьютере.
/// Возвращает bool - удалось ли занять.
/// Имя мьютекса - префикс Global и хэш пути исполнимого файла.
/// </summary>
bool unique_instance_acquire();




/// <summary>
/// Занимает мьютекс единственного экземпляра приложения в Logon сессии.
/// Возвращает bool - удалось ли занять.
/// Имя мьютекса - префикс Local и хэш пути исполнимого файла.
/// </summary>
bool unique_instance_in_logon_session_acquire();
