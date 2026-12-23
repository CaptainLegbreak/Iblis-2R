// Allocates a 0x24B8-byte panel (4-byte aligned) and constructs it: the base widget (0x140666EE0), its vtable, and
// its value-initialised tables (9, 21, 80 and 20 entries) and counters.
class Allocator_00000001404D7270
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_00000001417367E8[];   // 0x00000001417367E8
// iblis: differs the panel's vtable, only its address is used here
void* sub_0000000140666EE0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140666EE0
// iblis: differs the base widget constructor, called on raw memory with its two arguments passed through untyped

struct UIAlloc_1404D7270 {};
inline void* operator new(unsigned long long nSize, UIAlloc_1404D7270) noexcept
{
    return reinterpret_cast<Allocator_00000001404D7270*>(g_0000000141A87F18)->Alloc(nSize, 4);
}
inline void operator delete(void*, UIAlloc_1404D7270) noexcept {}

struct Entry18Data_1404D7270
{
    char data[0x18];
    Entry18Data_1404D7270();   // 0x000000014009A980
};
struct Entry18_1404D7270
{
    Entry18Data_1404D7270 tData;
};

struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
    InlineString16();   // 0x000000014005EF60
};
struct Entry48_1404D7270
{
    InlineString16 sText;
    char rest[0x20];
};

struct sub_1404D6310_String
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
};
struct sub_1404D6310_Object
{
    sub_1404D6310_String tName;
    void* pUnk28;
    void* pUnk30;
    void* pUnk38;

    sub_1404D6310_Object();   // 0x00000001404D6310
};
struct Entry40_1404D7270
{
    sub_1404D6310_Object tObject;
};

struct Entry78Data_1404D7270
{
    char data[0x78];
    Entry78Data_1404D7270();   // 0x00000001404D6340
};
struct Entry78_1404D7270
{
    Entry78Data_1404D7270 tData;
};

struct Base_1404D7270
{
    const void* pVtbl;
    char pad008[0x80];

    Base_1404D7270(void* pFirst, void* pSecond)
    {
        sub_0000000140666EE0(this, pFirst, pSecond);
        pVtbl = (const char*)g_00000001417367E8;
    }
};

struct Panel_1404D7270
{
    Base_1404D7270 tBase;                   // 0x0000
    Entry18_1404D7270 a088[9]{};            // 0x0088
    Entry48_1404D7270 a160[21]{};           // 0x0160
    Entry40_1404D7270 a748[80]{};           // 0x0748
    int n1B48 = 0;                          // 0x1B48
    char pad1B4C[4];
    Entry78_1404D7270 a1B50[20]{};          // 0x1B50
    int n24B0 = 0;                          // 0x24B0
    bool b24B4 = false;                     // 0x24B4

    Panel_1404D7270(void* pFirst, void* pSecond) : tBase(pFirst, pSecond) {}
};

// 0x00000001404D7270
Panel_1404D7270* sub_00000001404D7270(void* pUnused, void* pFirst, void* pSecond)
{
    return new (UIAlloc_1404D7270{}) Panel_1404D7270(pFirst, pSecond);
}
