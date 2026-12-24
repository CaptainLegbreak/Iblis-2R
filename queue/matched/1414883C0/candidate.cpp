struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    InlineString16();
};

inline InlineString16::InlineString16()
    : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
{
    pData[0] = 0;
}

extern const char g_00000001417339E8[];   // 0x00000001417339E8

struct sub_0000000141488190_Msg;
void sub_0000000141488190(sub_0000000141488190_Msg* pObject);   // 0x0000000141488190

struct Object_1414883C0
{
    void* pVtbl;                            // 0x00
    InlineString16 tName;                   // 0x08
    char unk0x30[0xA8 - 0x30];

    Object_1414883C0() : pVtbl((char*)g_00000001417339E8)
    {
        sub_0000000141488190((sub_0000000141488190_Msg*)this);
    }
};

// Allocates and constructs a protobuf message that starts with a name string.
// 0x00000001414883C0
Object_1414883C0* sub_00000001414883C0()
{
    return new (GetAllocator()->Alloc(0xA8, 0x10)) Object_1414883C0;
}
