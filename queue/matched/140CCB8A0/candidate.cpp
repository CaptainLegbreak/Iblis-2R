#include <new>

struct Allocator_140CCB8A0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416515F0[];   // 0x00000001416515F0
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs this unit's own types for the same values

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140CCB8A0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    String_140CCB8A0()
    {
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        nSize = 0;
        *pData = 0;
    }
    template <unsigned int N>
    String_140CCB8A0(const char (&szText)[N])
    {
        sub_000000014005CDB0(this, szText, N - 1);
    }
};

#pragma pack(push, 1)
struct Slot_140CCB8A0
{
    void* p;                                // 0x00
    bool b;                                 // 0x08
};
#pragma pack(pop)

struct Base_140CCB8A0
{
    virtual void Slot0();
    char unk0x008[0x88 - 0x8];

    Base_140CCB8A0(void* pFirst, void* pSecond);   // 0x00000001405F75A0
};

// The credits screen's text holder widget.
struct CreditsTextHolder_140CCB8A0 : Base_140CCB8A0
{
    String_140CCB8A0 tText;                 // 0x088
    void* p0B0;                             // 0x0B0
    void* p0B8;                             // 0x0B8
    void* p0C0;                             // 0x0C0
    void* p0C8;                             // 0x0C8
    int n0D0;                               // 0x0D0
    void* p0D8;                             // 0x0D8
    void* p0E0;                             // 0x0E0
    void* p0E8;                             // 0x0E8
    bool b0F0;                              // 0x0F0
    const void* pNameVtbl;                  // 0x0F8
    String_140CCB8A0 tName;                 // 0x100
    CreditsTextHolder_140CCB8A0* pOwner;    // 0x128
    void* p130;                             // 0x130
    void* p138;                             // 0x138
    void* p140;                             // 0x140
    bool b148;                              // 0x148
    bool b149;                              // 0x149
    bool b14A;                              // 0x14A
    void* p150;                             // 0x150
    void* p158;                             // 0x158
    void* p160;                             // 0x160
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    float f178;                             // 0x178
    char pad17C[4];
    Slot_140CCB8A0 t180;                    // 0x180
    int n18C;                               // 0x18C

    void Slot0() override;                  // 0x0000000140CCB730
    CreditsTextHolder_140CCB8A0(void* pFirst, void* pSecond)
        : Base_140CCB8A0(pFirst, pSecond), tText(), p0B0(0), p0B8(0), p0C0(0), p0C8(0), n0D0(0), p0D8(0), p0E0(0),
          p0E8(0), b0F0(true), pNameVtbl(g_00000001416515F0), tName("CreditsTextHolder"), pOwner(this), p130(0),
          p138(0), p140(0), b148(true), b149(true), b14A(false), p150(0), p158(0), p160(0), p168(0), p170(0),
          f178(1.0f), t180(), n18C(0)
    {
    }
};

// Allocates the 0x190-byte credits text holder from the shared allocator and constructs it. Null when the
// allocation fails.
// 0x0000000140CCB8A0
CreditsTextHolder_140CCB8A0* sub_0000000140CCB8A0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CCB8A0*>((char*)&g_0000000141998D18)->Alloc(0x190, 4);
    return pMemory ? new (pMemory) CreditsTextHolder_140CCB8A0(pFirst, pSecond) : nullptr;
}
