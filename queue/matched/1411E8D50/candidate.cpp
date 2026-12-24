// A generated protobuf (2.x) message's destructor: SharedDtor deletes its four string fields, then the repeated fields
// and the unknown-field metadata go, and the base resets the vtable.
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

// A blz string: the buffer is owned when nCapacity is not negative.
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
    static void operator delete(void* p) noexcept
    {
        IAllocator* pAllocator = GetAllocator();
        if (p)
            pAllocator->Free(p);
    }
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Array_1406B4820
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_00000001406D70E0(void* pThis);   // 0x00000001406D70E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct RepeatedPtrField_1411E8D50 : Array_1406B4820
{
    char aUnk10[0x08];                      // 0x10
    ~RepeatedPtrField_1411E8D50() { sub_00000001406B4820(this); }
};

struct RepeatedStringField_1411E8D50
{
    void** ppData;                          // 0x00
    int nCapacity;                          // 0x08
    int nCount;                             // 0x0C
    char aUnk10[0x08];                      // 0x10
    ~RepeatedStringField_1411E8D50() { sub_00000001406D70E0(this); }
};

struct Metadata_1411E8D50
{
    void* pData;                            // 0x08
    ~Metadata_1411E8D50() { sub_0000000140A02FE0(this); }
};

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416FCA28[];   // 0x00000001416FCA28

struct Base_1411E8D50
{
    const void* pVtbl;
    ~Base_1411E8D50() { pVtbl = g_000000014167F0C8; }
};

struct Message_1411E8D50 : Base_1411E8D50
{
    Metadata_1411E8D50 tMetadata;               // 0x08
    char aUnk10[0x20];                          // 0x10
    RepeatedPtrField_1411E8D50 tField30;        // 0x30
    char aUnk48[0x10];                          // 0x48
    RepeatedPtrField_1411E8D50 tField58;        // 0x58
    ProtoString_14132B2C0* pString70;           // 0x70
    RepeatedPtrField_1411E8D50 tField78;        // 0x78
    RepeatedStringField_1411E8D50 tStrings90;   // 0x90
    char aUnkA8[0x08];                          // 0xA8
    ProtoString_14132B2C0* pStringB0;           // 0xB0
    ProtoString_14132B2C0* pStringB8;           // 0xB8
    ProtoString_14132B2C0* pStringC0;           // 0xC0

    ~Message_1411E8D50();
    void SharedDtor();
};

inline void Message_1411E8D50::SharedDtor()
{
    if (pString70 != g_0000000141CFBD30)
        delete pString70;
    if (pStringB0 != g_0000000141CFBD30)
        delete pStringB0;
    if (pStringB8 != g_0000000141CFBD30)
        delete pStringB8;
    if (pStringC0 != g_0000000141CFBD30)
        delete pStringC0;
}

// 0x00000001411E8D50
Message_1411E8D50::~Message_1411E8D50()
{
    pVtbl = (const char*)g_00000001416FCA28;
    SharedDtor();
}
