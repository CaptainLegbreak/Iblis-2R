#include <new>
struct Allocator_1406576B0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18



// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_1406576B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    String_1406576B0() : pData(aInline), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
};

struct Base_1401AFA50
{
    virtual void Slot0();
    char unk0x008[0x108 - 0x8];

    Base_1401AFA50(const char* szName, void* pOwner);   // 0x00000001401AFA50
};

// The child widget: a text and two pointers over its base.
struct Member_1406576B0 : Base_1401AFA50
{
    String_1406576B0 t108;                  // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138

    void Slot0() override;                  // 0x0000000140186630
    Member_1406576B0(const char* szName, void* pOwner) : Base_1401AFA50(szName, pOwner), p130(nullptr), p138(nullptr) {}
};

struct Widget_1405F75A0
{
    virtual void Slot0();
    char unk0x008[0x88 - 0x8];

    Widget_1405F75A0(const char* szName, void* pOwner);   // 0x00000001405F75A0
};

struct Object_1406576B0 : Widget_1405F75A0
{
    void* p88;                              // 0x088
    int n90;                                // 0x090
    float f94;                              // 0x094
    float f98;                              // 0x098
    float f9C;                              // 0x09C
    float fA0;                              // 0x0A0
    float fA4;                              // 0x0A4
    bool bA8;                               // 0x0A8
    char unkA9[0xB0 - 0xA9];
    Member_1406576B0 tIndicator;            // 0x0B0

    void Slot0() override;                  // 0x00000001406574F0
    Object_1406576B0(const char* szName, void* pOwner)
        : Widget_1405F75A0(szName, pOwner), p88(nullptr), n90(0), f94(1.0f), f98(0.0f), f9C(0.0f), fA0(0.0f), fA4(0.0f), bA8(false),
          tIndicator("Indicator", this)
    {
    }
};
#pragma pack(pop)

// Allocates the 0x1F0-byte indicator widget from the shared allocator and constructs it with its "Indicator" child.
// Null when the allocation fails.
// 0x00000001406576B0
Object_1406576B0* sub_00000001406576B0(void* pUnused, const char* szName, void* pOwner)
{
    void* pMemory = reinterpret_cast<Allocator_1406576B0*>((char*)&g_0000000141998D18)->Alloc(0x1F0, 4);
    return pMemory ? new (pMemory) Object_1406576B0(szName, pOwner) : 0;
}
