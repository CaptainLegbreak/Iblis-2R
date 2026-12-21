struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator_1411A4650()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct ProtoString_1413B9650
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator_1411A4650()->Free(pMemory);
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417CE428[];   // 0x00000001417CE428
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Array_140724520
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct Base_1411A4650
{
    const void* pVtbl;                      // 0x00
    char aMetadata[0x10];                   // 0x08

    ~Base_1411A4650()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct Message_1411A4650 : Base_1411A4650
{
    ProtoString_1413B9650* pString18;       // 0x18
    Array_140724520 tItems20;               // 0x20
    char pad30[0x08];                       // 0x30
    Array_140724520 tItems38;               // 0x38

    ~Message_1411A4650()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (pString18 != g_0000000141DEAF58)
        {
            pVtbl = g_00000001417CE428;
            delete pString18;
        }
        else
            pVtbl = g_00000001417CE428;
        sub_0000000140724520(&tItems38);
        sub_0000000140724520(&tItems20);
    }
};

// 0x00000001411A4650
Message_1411A4650* sub_00000001411A4650(Message_1411A4650* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1411A4650();
    if (nFlags & 1)
        GetAllocator_1411A4650()->Free(pMessage);
    return pMessage;
}
