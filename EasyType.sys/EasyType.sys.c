#ifndef Ntddk_H

	#define Ntddk_H

	#include <ntddk.h>

#endif




#ifndef Wdf_H

	#define Wdf_H

	#include <wdf.h>

#endif




DRIVER_INITIALIZE
DriverEntry;

EVT_WDF_DRIVER_DEVICE_ADD
EasyTypeEvtDeviceAdd;




PDRIVER_OBJECT
DriverObject_ = 
0;




NTSTATUS
DriverEntry
(
	_In_ PDRIVER_OBJECT DriverObject,
	_In_ PUNICODE_STRING RegistryPath
)
{
	DriverObject_ = DriverObject;




	// NTSTATUS variable to record success or failure
	NTSTATUS status = STATUS_SUCCESS;

	// Allocate the driver configuration object
	WDF_DRIVER_CONFIG config;

	// Print "Hello World" for DriverEntry
	KdPrintEx((DPFLTR_IHVDRIVER_ID, DPFLTR_INFO_LEVEL, "EasyType: DriverEntry\n"));




	// Initialize the driver configuration object to register the
	// entry point for the EvtDeviceAdd callback, EasyTypeEvtDeviceAdd
	WDF_DRIVER_CONFIG_INIT
	(
		&config,
		EasyTypeEvtDeviceAdd
	);




	// Finally, create the driver object
	status =
	WdfDriverCreate
	(
		DriverObject,
		RegistryPath,
		WDF_NO_OBJECT_ATTRIBUTES,
		&config,
		WDF_NO_HANDLE
	);




	return
	status;
}




NTSTATUS
EasyTypeEvtDeviceAdd
(
	_In_ WDFDRIVER Driver,
	_Inout_ PWDFDEVICE_INIT DeviceInit
)
{
	// We're not using the driver object,
	// so we need to mark it as unreferenced
	UNREFERENCED_PARAMETER(Driver);

	NTSTATUS status;

	// Allocate the device object
	WDFDEVICE hDevice;

	// Print "Hello World"
	KdPrintEx((DPFLTR_IHVDRIVER_ID, DPFLTR_INFO_LEVEL, "EasyType: EasyTypeEvtDeviceAdd\n"));




	// Create the device object
	status =
	WdfDeviceCreate
	(
		&DeviceInit,
		WDF_NO_OBJECT_ATTRIBUTES,
		&hDevice
	);




	return
	status;
}
