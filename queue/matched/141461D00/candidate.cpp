struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        Init();
    }
    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Child_141461D00
{
    char pad00[0x30];
    unsigned int nHasBits;                  // 0x30
    char pad34[4];
    ProtoString_14132B2C0* pName;           // 0x38
};

extern const char g_00000001417339E8[];   // 0x00000001417339E8
extern const char g_0000000141730E3C[];   // 0x0000000141730E3C

struct Message_141461D00
{
    const void* pVtbl;                      // 0x00
    ProtoString_14132B2C0 tText;            // 0x08

};

struct sub_0000000141488190_Msg;
void sub_0000000141488190(sub_0000000141488190_Msg* m);   // 0x0000000141488190
// iblis: differs the message whose shared fields it sets
Child_141461D00* sub_00000001412B43E0(Message_141461D00* pThis);   // 0x00000001412B43E0
// iblis: differs the message whose child it makes, returning that child

// Constructs the message, then creates its child and names it "tsdk".
// 0x0000000141461D00
Message_141461D00* sub_0000000141461D00(Message_141461D00* pThis)
{
    pThis->pVtbl = g_00000001417339E8;
    pThis->tText.Init();
    sub_0000000141488190(reinterpret_cast<sub_0000000141488190_Msg*>(pThis));
    Child_141461D00* pChild = sub_00000001412B43E0(pThis);
    pChild->nHasBits |= 1;
    if (pChild->pName == g_0000000141CFBD30)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10);
        pChild->pName = pMemory ? new (pMemory) ProtoString_14132B2C0() : nullptr;
    }
    ((String_1400357E0*)(pChild->pName))->assign(g_0000000141730E3C, g_0000000141730E3C[0] ? 4 : 0);
    return pThis;
}
