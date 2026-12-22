#include <atomic>
#include <intrin.h>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
#pragma intrinsic(_InterlockedExchangeAdd)

inline void Free_140EDFAB0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_140EE3690;

struct Array_140EE3690
{
    Entry_140EE3690* pEntries; // 0x00
    unsigned int nCount;    // 0x08
};

void sub_0000000140EE3690(Array_140EE3690* pThis); // 0x0000000140EE3690

struct Part_140EDFAB0
{
    virtual void Destroy(int nFlags);
};

struct Shared_140EDFAB0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs; // 0x08
};

struct Object_140EDFAB0
{
    void* p00; // 0x00
    char pad08[0x10];
    void* p18; // 0x18
    char pad20[0x10];
    void* p30; // 0x30
    char pad38[0x10];
    void* p48; // 0x48
    char pad50[0x10];
    void* p60; // 0x60
    char pad68[0x8];
    void* p70; // 0x70
    char pad78[0x18];
    void* p90; // 0x90
    char pad98[0x8];
    void* hHandle; // 0xA0
    char padA8[0x18];
    void* pC0; // 0xC0
    char padC8[0x8];
    Shared_140EDFAB0* pShared; // 0xD0
    void* pD8; // 0xD8
    char padE0[0x8];
    void* pE8; // 0xE8
    char padF0[0x8];
    void* pF8; // 0xF8
    char pad100[0x8];
    void* p108; // 0x108
    char pad110[0x8];
    Array_140EE3690 tList; // 0x118
    char pad128[0x10];
    char aParts[0x38]; // 0x138, six parts at the first 8-byte boundary
};

inline void FreeAndClear_140EDFAB0(void*& pMemory)
{
    if (pMemory)
    {
        Free_140EDFAB0(pMemory);
        pMemory = nullptr;
    }
}

// Releases everything the object holds, newest member first.
// 0x0000000140EDFAB0
void sub_0000000140EDFAB0(Object_140EDFAB0* pThis)
{
    Part_140EDFAB0** ppParts = (Part_140EDFAB0**)(((unsigned long long)pThis->aParts + 7) & ~7ull);
    for (int i = 0; i < 6; ++i, ++ppParts)
    {
        Part_140EDFAB0* pPart = *ppParts;
        if (pPart)
        {
            pPart->Destroy(0);
            Free_140EDFAB0(pPart);
        }
        *ppParts = nullptr;
    }

    sub_0000000140EE3690(&pThis->tList);
    FreeAndClear_140EDFAB0(pThis->p108);
    FreeAndClear_140EDFAB0(pThis->pF8);
    FreeAndClear_140EDFAB0(pThis->pE8);
    FreeAndClear_140EDFAB0(pThis->pD8);
    Shared_140EDFAB0* pShared = pThis->pShared;
    if (pShared && ((*(std::atomic<int>*)(&pShared->nRefs))--) == 1)
        pShared->Release();
    FreeAndClear_140EDFAB0(pThis->pC0);
    CloseHandle(pThis->hHandle);
    FreeAndClear_140EDFAB0(pThis->p90);
    FreeAndClear_140EDFAB0(pThis->p70);
    FreeAndClear_140EDFAB0(pThis->p60);
    FreeAndClear_140EDFAB0(pThis->p48);
    FreeAndClear_140EDFAB0(pThis->p30);
    FreeAndClear_140EDFAB0(pThis->p18);
    FreeAndClear_140EDFAB0(pThis->p00);
}
