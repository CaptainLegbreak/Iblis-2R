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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The default allocator installed on first use (the project header needs <crtdbg.h>, which this compiler install lacks).
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator_415AEB00* g_0000000141E3F510;   // 0x0000000141E3F510
// iblis: differs matches sub_0000000140B3AC60 allocator type without the project header

inline IAllocator_415AEB00* GetAllocator_14133D490()
{
    if (!g_0000000141E3F510)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_0000000141E3F510;
}

void operator delete(void* pMemory, unsigned long long nSize) noexcept
{
    IAllocator_415AEB00* pAllocator = GetAllocator_14133D490();
    if (pMemory)
        pAllocator->Free(pMemory);
}

extern const char g_00000001417198A0[];   // 0x00000001417198A0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct ProtoString_14132B2C0
{
    void* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct SubMessage_14133D490
{
    virtual void Destroy(unsigned int nFlags);
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Array_1406B4820
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};

struct Array_1406D70E0
{
    void** ppData;                          // 0x00
    int nCapacity;                          // 0x08
    int nCount;                             // 0x0C
    ~Array_1406D70E0();   // 0x00000001406D70E0
};

struct IProvider;
extern IProvider* AuthSessionResponse_default_instance_;   // 0x0000000141D214A0

struct IProvider
{
    const void* pVtbl;
    void* pBlock;                           // 0x08
    char unk0x10[0x18 - 0x10];
    long long nBlockSize;                   // 0x18
    char unk0x20[0x38 - 0x20];
    Array_1406D70E0 tStrings38;                  // 0x38
    char unk0x48[0x50 - 0x48];
    ProtoString_14132B2C0* pString50;            // 0x50
    char unk0x58[0x70 - 0x58];
    SubMessage_14133D490* pSub70;           // 0x70
    ProtoString_14132B2C0* pString78;            // 0x78
    char unk0x80[0x88 - 0x80];
    Array_1406B4820 tArray88;                    // 0x88
    char unk0x98[0xA0 - 0x98];
    Array_1406B4820 tArrayA0;                    // 0xA0
    char unk0xB0[0xB8 - 0xB0];
    ProtoString_14132B2C0* pStringB8;            // 0xB8
};

void sub_00000001406B4820(Array_1406B4820* pArray);   // 0x00000001406B4820

inline void DestroyString_14133D490(ProtoString_14132B2C0* pString)
{
    if (pString != g_0000000141CFBD30 && pString)
        delete pString;
}

// 0x000000014133D490
void sub_000000014133D490(IProvider* pThis)
{
    pThis->pVtbl = g_00000001417198A0;
    DestroyString_14133D490(pThis->pString50);
    DestroyString_14133D490(pThis->pString78);
    DestroyString_14133D490(pThis->pStringB8);
    if (pThis != AuthSessionResponse_default_instance_ && pThis->pSub70)
        pThis->pSub70->Destroy(1);
    sub_00000001406B4820(&pThis->tArrayA0);
    sub_00000001406B4820(&pThis->tArray88);
    pThis->tStrings38.~Array_1406D70E0();
    if (pThis->nBlockSize >= 0)
    {
        void* pBlock = pThis->pBlock;
        sub_0000000140B3AC60()->Free(pBlock);
    }
    pThis->pVtbl = g_000000014167F0C8;
}
