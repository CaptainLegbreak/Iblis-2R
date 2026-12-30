#include <new>

struct sub_000000014060F510_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

extern char g_0000000141998D18[];   // 0x0000000141998D18
extern const char g_0000000141652F20[];   // 0x0000000141652F20

struct sub_00000001405E7FE0_Object;
sub_00000001405E7FE0_Object* sub_00000001405E7FE0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405E7FE0
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0

struct Base_14060F510
{
    char aBase[0xD0];
    Base_14060F510(void* pFirst, void* pSecond) { sub_00000001405E7FE0(this, pFirst, pSecond); }
};

struct LiteralString_14060F510
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    template <unsigned long long N>
    LiteralString_14060F510(const char (&szText)[N]) { sub_000000014005CDB0(this, szText, N - 1); }
};

struct InlineString_14060F510
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    InlineString_14060F510() : pData(aInline), nSize(0), nCapacity(0x800000000000000FULL) { pData[0] = 0; }
};

struct Vtbl_14060F510 : Base_14060F510
{
    Vtbl_14060F510(void* pFirst, void* pSecond) : Base_14060F510(pFirst, pSecond)
    {
        *reinterpret_cast<const void**>(this) = g_0000000141652F20;
    }
};

#pragma pack(push, 4)
struct Object_14060F510 : Vtbl_14060F510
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
    bool b100 = false; bool b101 = true; bool b102 = false;//                     // 0x100
    //                     // 0x101
    //                    // 0x102
    char pad103;
    unsigned long long n104 = 0;            // 0x104
    int n10C = 0;                           // 0x10C
    bool b110 = false;                      // 0x110
    char pad111[7];
    LiteralString_14060F510 tName = "";     // 0x118
    void* p140 = nullptr;                   // 0x140
    int n148 = -1;                          // 0x148
    int pad14C;
    InlineString_14060F510 tText;           // 0x150
    long long n178 = -1;                    // 0x178

    Object_14060F510(void* pFirst, void* pSecond) : Vtbl_14060F510(pFirst, pSecond)
    {
        
        
    }
};
#pragma pack(pop)
static_assert(sizeof(Object_14060F510) == 0x180, "size");

// Creates the 0x180-byte object: the shared base, empty name and text strings, and the derived defaults.
// 0x000000014060F510
Object_14060F510* sub_000000014060F510(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_000000014060F510_Heap*>(g_0000000141998D18)->Alloc(0x180, 4);
    return pMemory ? new (pMemory) Object_14060F510(pFirst, pSecond) : nullptr;
}
