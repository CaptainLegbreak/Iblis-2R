// Allocates a 0x24B8-byte panel (4-byte aligned) and constructs it: the base widget (0x1405F75A0), its vtable, and
// its value-initialised tables (9, 21, 80 and 20 entries) and counters.
class Allocator_000000014048AB20
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141649D40[];   // 0x0000000141649D40
void* sub_00000001405F75A0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405F75A0
// iblis: differs the base widget constructor, called on raw memory with its two arguments passed through untyped

struct UIAlloc_14048AB20 {};
inline void* operator new(unsigned long long nSize, UIAlloc_14048AB20) noexcept
{
    return reinterpret_cast<Allocator_000000014048AB20*>((char*)&g_0000000141998D18)->Alloc(nSize, 4);
}
inline void operator delete(void*, UIAlloc_14048AB20) noexcept {}

struct Entry18Data_14048AB20
{
    char data[0x18];
    Entry18Data_14048AB20();   // 0x000000014008A280
};
struct Entry18_14048AB20
{
    Entry18Data_14048AB20 tData;
};

struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
    InlineString16();   // 0x000000014005EDF0
};
struct Entry48_14048AB20
{
    InlineString16 sText;
    char rest[0x20];
};

struct sub_140489BC0_String
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
};
struct sub_140489BC0_Object
{
    sub_140489BC0_String tName;
    void* pUnk28;
    void* pUnk30;
    void* pUnk38;

    sub_140489BC0_Object();   // 0x0000000140489BC0
};
struct Entry40_14048AB20
{
    sub_140489BC0_Object tObject;
};

struct Entry78Data_14048AB20
{
    char data[0x78];
    Entry78Data_14048AB20();   // 0x0000000140489BF0
};
struct Entry78_14048AB20
{
    Entry78Data_14048AB20 tData;
};

struct Base_14048AB20
{
    const void* pVtbl;
    char pad008[0x80];

    Base_14048AB20(void* pFirst, void* pSecond)
    {
        sub_00000001405F75A0(this, pFirst, pSecond);
        pVtbl = (const char*)g_0000000141649D40;
    }
};

struct Panel_14048AB20
{
    Base_14048AB20 tBase;                   // 0x0000
    Entry18_14048AB20 a088[9]{};            // 0x0088
    Entry48_14048AB20 a160[21]{};           // 0x0160
    Entry40_14048AB20 a748[80]{};           // 0x0748
    int n1B48 = 0;                          // 0x1B48
    char pad1B4C[4];
    Entry78_14048AB20 a1B50[20]{};          // 0x1B50
    int n24B0 = 0;                          // 0x24B0
    bool b24B4 = false;                     // 0x24B4

    Panel_14048AB20(void* pFirst, void* pSecond) : tBase(pFirst, pSecond) {}
};

// 0x000000014048AB20
Panel_14048AB20* sub_000000014048AB20(void* pUnused, void* pFirst, void* pSecond)
{
    return new (UIAlloc_14048AB20{}) Panel_14048AB20(pFirst, pSecond);
}
