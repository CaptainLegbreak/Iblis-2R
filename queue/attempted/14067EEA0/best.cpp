#include <new>

struct sub_000000014067EEA0_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_000000014173FBA8[];   // 0x000000014173FBA8

struct sub_0000000140657920_Object;
sub_0000000140657920_Object* sub_0000000140657920(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140657920
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct Base_14067EEA0
{
    char aBase[0xD0];
    Base_14067EEA0(void* pFirst, void* pSecond) { sub_0000000140657920(this, pFirst, pSecond); }
};

struct LiteralString_14067EEA0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    template <unsigned long long N>
    LiteralString_14067EEA0(const char (&szText)[N]) { sub_000000014005CDA0(this, szText, N - 1); }
};

struct InlineString_14067EEA0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    InlineString_14067EEA0() : pData(aInline), nSize(0), nCapacity(0x800000000000000FULL) { aInline[0] = 0; }
};

struct Vtbl_14067EEA0 : Base_14067EEA0
{
    Vtbl_14067EEA0(void* pFirst, void* pSecond) : Base_14067EEA0(pFirst, pSecond)
    {
        *reinterpret_cast<const void**>(this) = g_000000014173FBA8;
    }
};

#pragma pack(push, 4)
struct Object_14067EEA0 : Vtbl_14067EEA0
{
    struct Header
    {
        void* p0D0 = nullptr;               // 0x0D0
        void* p0D8;                         // 0x0D8
        void* p0E0 = nullptr;               // 0x0E0
        void* p0E8 = nullptr;               // 0x0E8
        void* p0F0 = nullptr;               // 0x0F0
        bool b0F8;                          // 0x0F8
        Header()
        {
            b0F8 = true;
            p0D8 = nullptr;
        }
    } tHeader;
    char pad0FC[4];
    bool b100 = false;                      // 0x100
    bool b101 = true;                       // 0x101
    bool b102 = false;                      // 0x102
    char pad103;
    unsigned long long n104 = 0;            // 0x104
    int n10C = 0;                           // 0x10C
    bool b110 = false;                      // 0x110
    char pad111[7];
    LiteralString_14067EEA0 tName = "";     // 0x118
    void* p140 = nullptr;                   // 0x140
    int n148 = -1;                          // 0x148
    int pad14C;
    InlineString_14067EEA0 tText;           // 0x150
    long long n178 = -1;                    // 0x178

    Object_14067EEA0(void* pFirst, void* pSecond) : Vtbl_14067EEA0(pFirst, pSecond) {}
};
#pragma pack(pop)
static_assert(sizeof(Object_14067EEA0) == 0x180, "size");

// Creates the 0x180-byte object: the shared base, empty name and text strings, and the derived defaults.
// 0x000000014067EEA0
Object_14067EEA0* sub_000000014067EEA0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_000000014067EEA0_Heap*>(g_0000000141A87F18)->Alloc(0x180, 4);
    return pMemory ? new (pMemory) Object_14067EEA0(pFirst, pSecond) : nullptr;
}
