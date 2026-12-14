struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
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

extern char g_0000000141820868[];   // 0x0000000141820868

struct sub_00000001415167D0_Msg;
void sub_00000001415167D0(sub_00000001415167D0_Msg* pObject);   // 0x00000001415167D0

struct Object_141516A00
{
    void* pVtbl;                            // 0x00
    InlineString16 tName;                   // 0x08
    char unk0x30[0xA8 - 0x30];

    Object_141516A00() : pVtbl(g_0000000141820868)
    {
        sub_00000001415167D0((sub_00000001415167D0_Msg*)this);
    }
};

// Allocates and constructs a protobuf message that starts with a name string.
// 0x0000000141516A00
Object_141516A00* sub_0000000141516A00()
{
    return new (GetAllocator()->Alloc(0xA8, 0x10)) Object_141516A00;
}
