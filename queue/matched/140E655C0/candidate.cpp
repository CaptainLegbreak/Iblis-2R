#include <atomic>
#include <intrin.h>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
#pragma intrinsic(_InterlockedExchangeAdd)

inline void Free_140E655C0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Owner_140E6BDF0
{
    char pad00[0x38];
};

struct Array_140E68920
{
    Owner_140E6BDF0* pData; // 0x00
    unsigned int nCount;    // 0x08
};

void sub_0000000140E68920(Array_140E68920* pThis); // 0x0000000140E68920

struct Part_140E655C0
{
    virtual void Destroy(int nFlags);
};

struct Shared_140E655C0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs; // 0x08
};

struct Object_140E655C0
{
    void* p00; // 0x00
    char pad08[0x10];
    void* p18; // 0x18
    char pad20[8];
    void* p28; // 0x28
    char pad30[0x10];
    void* p40; // 0x40
    char pad48[0x10];
    void* p58; // 0x58
    char pad60[0x28];
    Array_140E68920 tArray; // 0x88
    void* p98;              // 0x98
    char padA0[8];
    void* pA8; // 0xA8
    char padB0[0x10];
    void* pC0; // 0xC0
    char padC8[0x10];
    void* hHandle; // 0xD8
    char padE0[8];
    Shared_140E655C0* pShared; // 0xE8
    char padF0[0x18];
    char aParts[0x20]; // 0x108, three parts at the first 8-byte boundary
};

inline void FreeAndClear_140E655C0(void*& pMemory)
{
    if (pMemory)
    {
        Free_140E655C0(pMemory);
        pMemory = nullptr;
    }
}

// Releases everything the object holds, newest member first.
// 0x0000000140E655C0
void sub_0000000140E655C0(Object_140E655C0* pThis)
{
    Part_140E655C0** ppParts = (Part_140E655C0**)(((unsigned long long)pThis->aParts + 7) & ~7ull);
    for (int i = 0; i < 3; ++i, ++ppParts)
    {
        Part_140E655C0* pPart = *ppParts;
        if (pPart)
        {
            pPart->Destroy(0);
            Free_140E655C0(pPart);
        }
        *ppParts = nullptr;
    }

    Shared_140E655C0* pShared = pThis->pShared;
    if (pShared && ((*(std::atomic<int>*)(&pShared->nRefs))--) == 1)
        pShared->Release();
    CloseHandle(pThis->hHandle);
    FreeAndClear_140E655C0(pThis->pC0);
    FreeAndClear_140E655C0(pThis->pA8);
    FreeAndClear_140E655C0(pThis->p98);
    sub_0000000140E68920(&pThis->tArray);
    FreeAndClear_140E655C0(pThis->p58);
    FreeAndClear_140E655C0(pThis->p40);
    FreeAndClear_140E655C0(pThis->p28);
    FreeAndClear_140E655C0(pThis->p18);
    FreeAndClear_140E655C0(pThis->p00);
}
