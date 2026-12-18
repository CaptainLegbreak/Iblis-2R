// 0x0000000141239E20  bc named_mutex.win32.cpp: releases the mutex, verifying the Win32 call succeeded.
#include "D2Assert.h"

typedef int BOOL;
typedef void* HANDLE;
extern "C" __declspec(dllimport) BOOL __stdcall ReleaseMutex(HANDLE hMutex);

struct NamedMutex
{
    HANDLE hMutex;   // +0x00
};

// 0x0000000141239E20
void sub_0000000141239E20(NamedMutex* pMutex)
{
    const BOOL bResult = ReleaseMutex(pMutex->hMutex);
#line 66 "package_cache\\bc\\0.13.9\\src\\named_mutex.win32.cpp"
    D2_VERIFY(bResult);
}
