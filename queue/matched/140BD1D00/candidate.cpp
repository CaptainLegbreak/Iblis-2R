// Registers COM shutdown at exit and quick exit, then starts COM for this thread as a single-threaded apartment.
extern "C" __declspec(dllimport) long __stdcall CoInitializeEx(void* pReserved, unsigned long nCoInit);
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());
extern "C" int __cdecl sub_000000014156E10C(void (__cdecl* pfnExit)());   // 0x000000014156E10C
void __cdecl sub_0000000140BD1CF0();   // 0x0000000140BD1CF0
void sub_0000000140BD1C80();   // 0x0000000140BD1C80

// 0x0000000140BD1D00
int sub_0000000140BD1D00()
{
    atexit(sub_0000000140BD1CF0);
    sub_000000014156E10C(sub_0000000140BD1CF0);
    CoInitializeEx(nullptr, 2);
    sub_0000000140BD1C80();
    return 0;
}
