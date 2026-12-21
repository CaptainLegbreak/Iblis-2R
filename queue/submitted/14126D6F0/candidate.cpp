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

// A blz string: the buffer is owned when nCapacity is not negative.
struct ProtoString_1413B9650
{
    void* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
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
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Array_140724520
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140746DE0(void* pThis);   // 0x0000000140746DE0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct RepeatedPtrField_14126D6F0 : Array_140724520
{
    char aUnk10[0x08];                      // 0x10
    ~RepeatedPtrField_14126D6F0() { sub_0000000140724520(this); }
};

struct RepeatedStringField_14126D6F0
{
    void** ppData;                          // 0x00
    int nCapacity;                          // 0x08
    int nCount;                             // 0x0C
    char aUnk10[0x08];                      // 0x10
    ~RepeatedStringField_14126D6F0() { sub_0000000140746DE0(this); }
};

struct Metadata_14126D6F0
{
    void* pData;                            // 0x08
    ~Metadata_14126D6F0() { sub_0000000140A7CCF0(this); }
};

extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern const char g_00000001417EA208[];   // 0x00000001417EA208

struct Base_14126D6F0
{
    const void* pVtbl;
    ~Base_14126D6F0() { pVtbl = g_000000014176C5F0; }
};

struct Message_14126D6F0 : Base_14126D6F0
{
    Metadata_14126D6F0 tMetadata;               // 0x08
    char aUnk10[0x20];                          // 0x10
    RepeatedPtrField_14126D6F0 tField30;        // 0x30
    char aUnk48[0x10];                          // 0x48
    RepeatedPtrField_14126D6F0 tField58;        // 0x58
    ProtoString_1413B9650* pString70;           // 0x70
    RepeatedPtrField_14126D6F0 tField78;        // 0x78
    RepeatedStringField_14126D6F0 tStrings90;   // 0x90
    char aUnkA8[0x08];                          // 0xA8
    ProtoString_1413B9650* pStringB0;           // 0xB0
    ProtoString_1413B9650* pStringB8;           // 0xB8
    ProtoString_1413B9650* pStringC0;           // 0xC0

    ~Message_14126D6F0();
    void SharedDtor();
};

inline void Message_14126D6F0::SharedDtor()
{
    if (pString70 != g_0000000141DEAF58)
        delete pString70;
    if (pStringB0 != g_0000000141DEAF58)
        delete pStringB0;
    if (pStringB8 != g_0000000141DEAF58)
        delete pStringB8;
    if (pStringC0 != g_0000000141DEAF58)
        delete pStringC0;
}

// 0x000000014126D6F0
Message_14126D6F0::~Message_14126D6F0()
{
    pVtbl = g_00000001417EA208;
    SharedDtor();
}
