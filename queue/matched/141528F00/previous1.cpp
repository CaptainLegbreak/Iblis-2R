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

extern char g_00000001418218A8[];   // 0x00000001418218A8

struct Message_141528CA0;
void sub_0000000141528CA0(Message_141528CA0* pObject);   // 0x0000000141528CA0

struct Object_141528F00
{
    void* pVtbl;                            // 0x00
    InlineString16 tName;                   // 0x08
    char unk0x30[0xB8 - 0x30];

    Object_141528F00() : pVtbl(g_00000001418218A8)
    {
        sub_0000000141528CA0((Message_141528CA0*)this);
    }
};

// Allocates and constructs a protobuf message that starts with a name string.
// 0x0000000141528F00
Object_141528F00* sub_0000000141528F00()
{
    return new (GetAllocator()->Alloc(0xB8, 0x10)) Object_141528F00;
}
