#include <new>
#include <atomic>

struct Allocator_140D4F630
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_000000014179F7A8[];   // 0x000000014179F7A8
extern const char g_000000014173E278[];   // 0x000000014173E278
void* sub_0000000140666EE0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140666EE0
// iblis: differs the caller passes the constructor its two arguments, which its body may never read
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140D4F630
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    String_140D4F630()
    {
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        nSize = 0;
        *pData = 0;
    }
    template <unsigned int N>
    String_140D4F630(const char (&szText)[N])
    {
        sub_000000014005CDA0(this, szText, N - 1);
    }
};

#pragma pack(push, 4)
struct Slot_140D4F630
{
    std::atomic<void*> p{nullptr};          // 0x00
    bool b = false;                         // 0x08
};
#pragma pack(pop)

struct Base_140D4F630
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x88 - 0x8];

    Base_140D4F630(void* pFirst, void* pSecond) { sub_0000000140666EE0(this, pFirst, pSecond); }
};

// The object's vtable goes in before its members are set.
struct Derived_140D4F630 : Base_140D4F630
{
    Derived_140D4F630(void* pFirst, void* pSecond) : Base_140D4F630(pFirst, pSecond) { pVtbl = g_000000014179F7A8; }
};

// The credits screen's text holder widget.
struct CreditsTextHolder_140D4F630 : Derived_140D4F630
{
    String_140D4F630 tText;                 // 0x088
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
    String_140D4F630 tName;                 // 0x100
    CreditsTextHolder_140D4F630* pOwner;    // 0x128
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
    Slot_140D4F630 t180;                    // 0x180
    int n18C;                               // 0x18C

    CreditsTextHolder_140D4F630(void* pFirst, void* pSecond)
        : Derived_140D4F630(pFirst, pSecond), tText(), p0B0(0), p0B8(0), p0C0(0), p0C8(0), n0D0(0), p0D8(0), p0E0(0),
          p0E8(0), b0F0(true), pNameVtbl(g_000000014173E278), tName("CreditsTextHolder"), pOwner(this), p130(0),
          p138(0), p140(0), b148(true), b149(true), b14A(false), p150(0), p158(0), p160(0), p168(0), p170(0),
          f178(1.0f),  n18C(0)
    {
    }
};

// Allocates the 0x190-byte credits text holder from the shared allocator and constructs it. Null when the
// allocation fails.
// 0x0000000140D4F630
CreditsTextHolder_140D4F630* sub_0000000140D4F630(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140D4F630*>(g_0000000141A87F18)->Alloc(0x190, 4);
    return pMemory ? new (pMemory) CreditsTextHolder_140D4F630(pFirst, pSecond) : nullptr;
}
