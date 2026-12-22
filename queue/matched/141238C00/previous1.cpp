// 0x0000000141238C00  destructor of a generated protobuf (2.x) message: frees its string field unless it is the
// shared empty string, frees its raw buffer field, then destroys its repeated field and unknown fields and leaves
// the base vtable.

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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ProtoString_1413B9650
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (negative while the text is inline)

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Raw_141238C00
{
    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

extern const char g_00000001417E29A8[];   // 0x00000001417E29A8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct Member08_141238C00
{
    unsigned long long nFirst;
    ~Member08_141238C00()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

struct Member18_141238C00
{
    unsigned long long nFirst;
    ~Member18_141238C00()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

struct Base_141238C00
{
    const void* pVtbl;                  // 0x00
    ~Base_141238C00()
    {
        pVtbl = g_000000014176C5F0;
    }
};

struct sub_0000000141238C00 : Base_141238C00
{
    Member08_141238C00 tUnknownFields;  // 0x08
    char aPad10[0x08];
    Member18_141238C00 tRepeated;       // 0x18
    char aPad20[0x10];
    Raw_141238C00* pRaw;                // 0x30
    char aPad38[0x10];
    ProtoString_1413B9650* pText;       // 0x48

    ~sub_0000000141238C00();
};

// 0x0000000141238C00
sub_0000000141238C00::~sub_0000000141238C00()
{
    // non-original: the class's vtable store, written once per branch so it stays after the empty-string check
    if (pText != g_0000000141DEAF58)
    {
        pVtbl = g_00000001417E29A8;
        if (pText)
            delete pText;
    }
    else
        pVtbl = g_00000001417E29A8;
    delete pRaw;
}
