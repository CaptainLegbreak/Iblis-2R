typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

inline void Free_140EE98F0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Owner_140EF0120
{
    char pad00[0x38];
};

struct Array_140EECC50
{
    Owner_140EF0120* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

void sub_0000000140EECC50(Array_140EECC50* pThis);   // 0x0000000140EECC50

struct Part_140EE98F0
{
    virtual void Destroy(int nFlags);
};

struct Shared_140EE98F0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;        // 0x08
};

struct Object_140EE98F0
{
    void* p00;                  // 0x00
    char pad08[0x10];
    void* p18;                  // 0x18
    char pad20[8];
    void* p28;                  // 0x28
    char pad30[0x10];
    void* p40;                  // 0x40
    char pad48[0x10];
    void* p58;                  // 0x58
    char pad60[0x28];
    Array_140EECC50 tArray;     // 0x88
    void* p98;                  // 0x98
    char padA0[8];
    void* pA8;                  // 0xA8
    char padB0[0x10];
    void* pC0;                  // 0xC0
    char padC8[0x10];
    void* hHandle;              // 0xD8
    char padE0[8];
    Shared_140EE98F0* pShared;  // 0xE8
    char padF0[0x18];
    char aParts[0x20];          // 0x108, three parts at the first 8-byte boundary
};

inline void FreeAndClear_140EE98F0(void*& pMemory)
{
    if (pMemory)
    {
        Free_140EE98F0(pMemory);
        pMemory = nullptr;
    }
}

// Releases everything the object holds, newest member first.
// 0x0000000140EE98F0
void sub_0000000140EE98F0(Object_140EE98F0* pThis)
{
    Part_140EE98F0** ppParts = (Part_140EE98F0**)(((unsigned long long)pThis->aParts + 7) & ~7ull);
    for (int i = 0; i < 3; ++i, ++ppParts)
    {
        Part_140EE98F0* pPart = *ppParts;
        if (pPart)
        {
            pPart->Destroy(0);
            Free_140EE98F0(pPart);
        }
        *ppParts = nullptr;
    }

    Shared_140EE98F0* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Release();
    CloseHandle(pThis->hHandle);
    FreeAndClear_140EE98F0(pThis->pC0);
    FreeAndClear_140EE98F0(pThis->pA8);
    FreeAndClear_140EE98F0(pThis->p98);
    sub_0000000140EECC50(&pThis->tArray);
    FreeAndClear_140EE98F0(pThis->p58);
    FreeAndClear_140EE98F0(pThis->p40);
    FreeAndClear_140EE98F0(pThis->p28);
    FreeAndClear_140EE98F0(pThis->p18);
    FreeAndClear_140EE98F0(pThis->p00);
}
