// A message destructor: frees its three owned strings and its sub-message, tears down the repeated fields, then
// falls back to the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The default allocator installed on first use (the project header needs <crtdbg.h>, which this compiler install lacks).
struct DefaultAllocator_1413CB8F0
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator_1413CB8F0 g_0000000141F2E6B8;   // 0x0000000141F2E6B8
// iblis: differs the project allocator header needs <new>, replaced by a local one-field type
extern IAllocator_415AEB00* g_0000000141F2E780;   // 0x0000000141F2E780
// iblis: differs matches sub_0000000140BB4BD0 allocator type without the project header

inline IAllocator_415AEB00* GetAllocator_1413CB8F0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void operator delete(void* pMemory, unsigned long long nSize) noexcept
{
    IAllocator_415AEB00* pAllocator = GetAllocator_1413CB8F0();
    if (pMemory)
        pAllocator->Free(pMemory);
}

extern const char g_00000001418065C0[];   // 0x00000001418065C0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct String_1413CB8F0
{
    void* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10

    ~String_1413CB8F0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct SubMessage_1413CB8F0
{
    virtual void Destroy(unsigned int nFlags);
};

extern String_1413CB8F0* g_0000000141DEAF58;   // 0x0000000141DEAF58
// iblis: differs the shared empty string, typed as this unit's string so it can be compared and deleted

struct Array_140724520
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};

struct Array_140746DE0
{
    void** ppData;                          // 0x00
    int nCapacity;                          // 0x08
    int nCount;                             // 0x0C
    ~Array_140746DE0();   // 0x0000000140746DE0
};

struct Message_1413CB8F0;
extern Message_1413CB8F0* g_0000000141E106B0;   // 0x0000000141E106B0
// iblis: differs the message's default instance, compared against this to skip the sub-message delete

struct Message_1413CB8F0
{
    const void* pVtbl;
    void* pBlock;                           // 0x08
    char unk0x10[0x18 - 0x10];
    long long nBlockSize;                   // 0x18
    char unk0x20[0x38 - 0x20];
    Array_140746DE0 tStrings38;                  // 0x38
    char unk0x48[0x50 - 0x48];
    String_1413CB8F0* pString50;            // 0x50
    char unk0x58[0x70 - 0x58];
    SubMessage_1413CB8F0* pSub70;           // 0x70
    String_1413CB8F0* pString78;            // 0x78
    char unk0x80[0x88 - 0x80];
    Array_140724520 tArray88;                    // 0x88
    char unk0x98[0xA0 - 0x98];
    Array_140724520 tArrayA0;                    // 0xA0
    char unk0xB0[0xB8 - 0xB0];
    String_1413CB8F0* pStringB8;            // 0xB8
};

void sub_0000000140724520(Array_140724520* pArray);   // 0x0000000140724520

inline void DestroyString_1413CB8F0(String_1413CB8F0* pString)
{
    if (pString != g_0000000141DEAF58 && pString)
        delete pString;
}

// 0x00000001413CB8F0
void sub_00000001413CB8F0(Message_1413CB8F0* pThis)
{
    pThis->pVtbl = g_00000001418065C0;
    DestroyString_1413CB8F0(pThis->pString50);
    DestroyString_1413CB8F0(pThis->pString78);
    DestroyString_1413CB8F0(pThis->pStringB8);
    if (pThis != g_0000000141E106B0 && pThis->pSub70)
        pThis->pSub70->Destroy(1);
    sub_0000000140724520(&pThis->tArrayA0);
    sub_0000000140724520(&pThis->tArray88);
    pThis->tStrings38.~Array_140746DE0();
    if (pThis->nBlockSize >= 0)
    {
        void* pBlock = pThis->pBlock;
        sub_0000000140BB4BD0()->Free(pBlock);
    }
    pThis->pVtbl = g_000000014176C5F0;
}
