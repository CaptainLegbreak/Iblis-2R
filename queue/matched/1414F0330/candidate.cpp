struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_1413B9650()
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
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct Child_1414F0330
{
    char pad00[0x30];
    unsigned int nHasBits;                  // 0x30
    char pad34[4];
    ProtoString_1413B9650* pName;           // 0x38
};

extern const char g_0000000141820868[];   // 0x0000000141820868
extern const char g_000000014181D99C[];   // 0x000000014181D99C

struct Message_1414F0330
{
    const void* pVtbl;                      // 0x00
    ProtoString_1413B9650 tText;            // 0x08

};

struct sub_00000001415167D0_Msg;
void sub_00000001415167D0(sub_00000001415167D0_Msg* m);   // 0x00000001415167D0
// iblis: differs the message whose shared fields it sets
Child_1414F0330* sub_000000014133AE90(Message_1414F0330* pThis);   // 0x000000014133AE90
// iblis: differs the message whose child it makes, returning that child

// Constructs the message, then creates its child and names it "tsdk".
// 0x00000001414F0330
Message_1414F0330* sub_00000001414F0330(Message_1414F0330* pThis)
{
    pThis->pVtbl = g_0000000141820868;
    pThis->tText.Init();
    sub_00000001415167D0(reinterpret_cast<sub_00000001415167D0_Msg*>(pThis));
    Child_1414F0330* pChild = sub_000000014133AE90(pThis);
    pChild->nHasBits |= 1;
    if (pChild->pName == g_0000000141DEAF58)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10);
        pChild->pName = pMemory ? new (pMemory) ProtoString_1413B9650() : nullptr;
    }
    ((String_140035890*)(pChild->pName))->assign(g_000000014181D99C, g_000000014181D99C[0] ? 4 : 0);
    return pThis;
}
