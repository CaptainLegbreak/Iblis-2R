// The Debug build's source for this function (Iblis-2R-Debug 0x1437D08B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "malloc.h"
namespace dbg_1437D0050 {
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(int, int, void*, int, void*, int);

static __forceinline void* _bcGetWideString(void* string, void* stringW, void* stringWCount)
{
    int count = MultiByteToWideChar(0xFDE9, 0, string, -1, stringW, *(int*)&stringWCount);
    return (void*)(long long)(count > 0 ? count - 1 : 0);
}

}
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
extern "C" __declspec(dllimport) int __stdcall MessageBoxW(int, void*, void*, int);
extern "C" __declspec(dllimport) void __stdcall TerminateProcess(void*, int);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
struct Object_1437D08B0;
struct Object_1437D08B0
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
};

static __forceinline void* _bcGetWideString(void* a0, void* a1, void* a2) { return (void*)dbg_1437D0050::_bcGetWideString((void*)a0, (void*)a1, (void*)a2); }
unsigned long long sub_0000000140B55930_BuildTitle(char const*, wchar_t*, unsigned long long);   // 0x0000000140B55930
static __forceinline void* Call_sub_0000000140B55930_BuildTitle(void* a0, void* a1, void* a2) { return (void*)(unsigned long long)sub_0000000140B55930_BuildTitle((char const*)a0, (wchar_t*)a1, (unsigned long long)(unsigned long long)a2); }
long long sub_0000000140B55A60(char const*, unsigned int, wchar_t*, long long);   // 0x0000000140B55A60
static __forceinline void* Call_sub_0000000140B55A60(void* a0, int a1, void* a2, void* a3) { return (void*)(unsigned long long)sub_0000000140B55A60((char const*)a0, (unsigned int)a1, (wchar_t*)a2, (long long)(unsigned long long)a3); }

// 0x0000000140B560A0
bool sub_0000000140B560A0(void* pArg1, void* pArg2, void* pArg3, void* pArg4, int nArg5)
{
    int nLocal1 = IsDebuggerPresent();
    void* pLocal2 = nLocal1 ? (void*)"\n\nPress OK to exit\nPress Cancel to break to debugger" : (void*)"\n\nPress OK to exit\nPress Cancel to ignore";
    unsigned long long nLocal3 = (unsigned long long)(&((Object_1437D08B0*)Call_sub_0000000140B55930_BuildTitle(pArg1, 0, 0))->n01);
    void* pLocal4 = _alloca(nLocal3 << 1);
    Call_sub_0000000140B55930_BuildTitle(pArg1, pLocal4, (void*)nLocal3);
    void* pLocal5 = _bcGetWideString(pArg2, 0, 0);
    void* pLocal6 = Call_sub_0000000140B55A60(pArg4, nArg5, 0, 0);
    void* pLocal7 = _bcGetWideString(pArg3, 0, 0);
    void* pLocal8 = _bcGetWideString(pLocal2, 0, 0);
    void* pLocal9 = pLocal6 ? (void*)"\n\n" : (void*)"";
    unsigned long long nLocal10 = (unsigned long long)_bcGetWideString(pLocal9, 0, 0);
    void* pLocal11 = pLocal7 ? (void*)"\n\n" : (void*)"";
    void* pLocal12 = _bcGetWideString(pLocal11, 0, 0);
    void* pLocal13 = (void*)((long long)((char*)pLocal5 + nLocal10) + (long long)pLocal6 + (long long)pLocal12 + (long long)pLocal7 + (long long)pLocal8 + 1);
    void* pLocal14 = _alloca((long long)pLocal13 << 1);
    unsigned long long nLocal15 = (unsigned long long)_bcGetWideString(pArg2, pLocal14, pLocal13);
    nLocal15 += (unsigned long long)_bcGetWideString(pLocal9, (short*)pLocal14 + (nLocal15), (char*)pLocal13 - nLocal15);
    nLocal15 += (unsigned long long)Call_sub_0000000140B55A60(pArg4, nArg5, (short*)pLocal14 + (nLocal15), (char*)pLocal13 - nLocal15);
    nLocal15 += (unsigned long long)_bcGetWideString(pLocal11, (short*)pLocal14 + (nLocal15), (char*)pLocal13 - nLocal15);
    nLocal15 += (unsigned long long)_bcGetWideString(pArg3, (short*)pLocal14 + (nLocal15), (char*)pLocal13 - nLocal15);
    nLocal15 += (unsigned long long)_bcGetWideString(pLocal2, (short*)pLocal14 + (nLocal15), (char*)pLocal13 - nLocal15);
    int nLocal16 = MessageBoxW(0, pLocal14, pLocal4, 17);
    if (nLocal16 == 1)
    {
        TerminateProcess(GetCurrentProcess(), 1);
    }
    return nLocal1 || IsDebuggerPresent();
}
