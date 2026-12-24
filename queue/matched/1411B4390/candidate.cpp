// 0x00000001411B4390  destructor of a generated protobuf (2.x) message: frees its string field unless it is the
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

extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ProtoString_14132B2C0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (negative while the text is inline)

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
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
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Raw_1411B4390
{
    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

extern const char g_00000001416F5450[];   // 0x00000001416F5450
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct Member08_1411B4390
{
    unsigned long long nFirst;
    ~Member08_1411B4390()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

struct Member18_1411B4390
{
    unsigned long long nFirst;
    ~Member18_1411B4390()
    {
        sub_00000001406B4820((Array_1406B4820*)this);
    }
};

struct Base_1411B4390
{
    const void* pVtbl;                  // 0x00
    ~Base_1411B4390()
    {
        pVtbl = g_000000014167F0C8;
    }
};

struct sub_00000001411B4390 : Base_1411B4390
{
    Member08_1411B4390 tUnknownFields;  // 0x08
    char aPad10[0x08];
    Member18_1411B4390 tRepeated;       // 0x18
    char aPad20[0x10];
    Raw_1411B4390* pRaw;                // 0x30
    char aPad38[0x10];
    ProtoString_14132B2C0* pText;       // 0x48

    ~sub_00000001411B4390();
};

// 0x00000001411B4390
sub_00000001411B4390::~sub_00000001411B4390()
{
    // non-original: the class's vtable store, written once per branch so it stays after the empty-string check
    if (pText != g_0000000141CFBD30)
    {
        pVtbl = g_00000001416F5450;
        if (pText)
            delete pText;
    }
    else
        pVtbl = g_00000001416F5450;
    delete pRaw;
}
