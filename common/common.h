/* ќбщее, необходимое дл€ передачи управл€ющих оконных сообщений
 * 
*/

#define HookController64WindowClassName (L"WindowClass9C9A63F636E54685887172BEC782F0A0")
#define HookController32WindowClassName (L"WindowClassCB2CD06E8EBB483BA105CDDF172B5FA0")

#define WM_HOOK_CONTROLLER_HOOK (WM_APP + 22)
#define WM_HOOK_CONTROLLER_UNHOOK (WM_APP + 24)

#define EasyTypeRegistryRootKey (CurrentUser)
#define EasyTypeRegistrySubKey (L"Software\\EmmiSoft\\EasyType")
#define EasyTypeRegistrySwitchKeyValue (L"SwitchKey")
