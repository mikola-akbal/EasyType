#ifndef Ntddk_H

	#define Ntddk_H

	#include <ntddk.h>

#endif




#ifndef Wdf_H

	#define Wdf_H

	#include <wdf.h>

#endif




#include "Библиотеки\Generic.h"
#include "Библиотеки\Журнал.h"




extern "C"
DRIVER_INITIALIZE
DriverEntry;




extern "C"
NTSTATUS
DriverEntry
(
	_In_ PDRIVER_OBJECT  DriverObject,
	_In_ PUNICODE_STRING RegistryPath
)
{
	WDF_DRIVER_CONFIG
	Конфигурация_Драйвера_WDF;




	WDF_DRIVER_CONFIG_INIT
	(
		&Конфигурация_Драйвера_WDF,		// [out]          PWDF_DRIVER_CONFIG        Config
		null							// [in, optional] PFN_WDF_DRIVER_DEVICE_ADD EvtDriverDeviceAdd
	);




	NTSTATUS
	Результат =
	WdfDriverCreate
	(
		DriverObject,					// [in]            PDRIVER_OBJECT         DriverObject
		RegistryPath,					// [in]            PCUNICODE_STRING       RegistryPath
		WDF_NO_OBJECT_ATTRIBUTES,		// [in, optional]  PWDF_OBJECT_ATTRIBUTES DriverAttributes
		&Конфигурация_Драйвера_WDF,		// [in]            PWDF_DRIVER_CONFIG     DriverConfig
		WDF_NO_HANDLE					// [out, optional] WDFDRIVER              *Driver
	);




	if (Результат != STATUS_SUCCESS)
	{
		return
		Результат;
	}




	// Инициализация

	Журнал::Сообщение(L"Драйвер WDF успешно создан");




	return
	STATUS_SUCCESS;
}
