#include <atomic>
#include <intrin.h>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
#pragma intrinsic(_InterlockedExchangeAdd)

inline void Free_140E5B7E0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_140E5F3C0;

struct Array_140E5F3C0
{
    Entry_140E5F3C0* pEntries; // 0x00
    unsigned int nCount;    // 0x08
};

void sub_0000000140E5F3C0(Array_140E5F3C0* pThis); // 0x0000000140E5F3C0

struct Part_140E5B7E0
{
    virtual void Destroy(int nFlags);
};

struct Shared_140E5B7E0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs; // 0x08
};

struct Object_140E5B7E0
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
    Shared_140E5B7E0* pShared; // 0xD0
    void* pD8; // 0xD8
    char padE0[0x8];
    void* pE8; // 0xE8
    char padF0[0x8];
    void* pF8; // 0xF8
    char pad100[0x8];
    void* p108; // 0x108
    char pad110[0x8];
    Array_140E5F3C0 tList; // 0x118
    char pad128[0x10];
    char aParts[0x38]; // 0x138, six parts at the first 8-byte boundary
};

inline void FreeAndClear_140E5B7E0(void*& pMemory)
{
    if (pMemory)
    {
        Free_140E5B7E0(pMemory);
        pMemory = nullptr;
    }
}

// Releases everything the object holds, newest member first.
// 0x0000000140E5B7E0
void sub_0000000140E5B7E0(Object_140E5B7E0* pThis)
{
    Part_140E5B7E0** ppParts = (Part_140E5B7E0**)(((unsigned long long)pThis->aParts + 7) & ~7ull);
    for (int i = 0; i < 6; ++i, ++ppParts)
    {
        Part_140E5B7E0* pPart = *ppParts;
        if (pPart)
        {
            pPart->Destroy(0);
            Free_140E5B7E0(pPart);
        }
        *ppParts = nullptr;
    }

    sub_0000000140E5F3C0(&pThis->tList);
    FreeAndClear_140E5B7E0(pThis->p108);
    FreeAndClear_140E5B7E0(pThis->pF8);
    FreeAndClear_140E5B7E0(pThis->pE8);
    FreeAndClear_140E5B7E0(pThis->pD8);
    Shared_140E5B7E0* pShared = pThis->pShared;
    if (pShared && ((*(std::atomic<int>*)(&pShared->nRefs))--) == 1)
        pShared->Release();
    FreeAndClear_140E5B7E0(pThis->pC0);
    CloseHandle(pThis->hHandle);
    FreeAndClear_140E5B7E0(pThis->p90);
    FreeAndClear_140E5B7E0(pThis->p70);
    FreeAndClear_140E5B7E0(pThis->p60);
    FreeAndClear_140E5B7E0(pThis->p48);
    FreeAndClear_140E5B7E0(pThis->p30);
    FreeAndClear_140E5B7E0(pThis->p18);
    FreeAndClear_140E5B7E0(pThis->p00);
}
