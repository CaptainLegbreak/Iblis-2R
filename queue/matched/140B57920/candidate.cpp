// Registers COM shutdown at exit and quick exit, then starts COM for this thread as a single-threaded apartment.
extern "C" __declspec(dllimport) long __stdcall CoInitializeEx(void* pReserved, unsigned long nCoInit);
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());
extern "C" int __cdecl sub_00000001414DFACC(void (__cdecl* pfnExit)());   // 0x00000001414DFACC
void __cdecl sub_0000000140B57910();   // 0x0000000140B57910
void sub_0000000140B578A0();   // 0x0000000140B578A0

// 0x0000000140B57920
int sub_0000000140B57920()
{
    atexit(sub_0000000140B57910);
    sub_00000001414DFACC(sub_0000000140B57910);
    CoInitializeEx(nullptr, 2);
    sub_0000000140B578A0();
    return 0;
}
