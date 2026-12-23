#include <new>

struct Allocator_140682150
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void* sub_00000001406732B0(void*, void*, void*);   // 0x00000001406732B0
// iblis: differs the panel base is built through untyped pointers here, as in 0x1406BD2A0
extern const char g_0000000141799C98[];   // 0x0000000141799C98

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Base_140CFA8B0
{
    const void* pVtbl;                          // 0x000
    char unknown0x008[0x558 - 8];

    Base_140CFA8B0(void* a, void* b) { sub_00000001406732B0(this, a, b); }
};

struct Range_140CFA8B0
{
    void* p00;
    void* p08;
    long long n10;
    void* p18;
};

struct Pair_140CFA8B0
{
    void* p00;
    void* p08;
};

// A widget that shows a value.
struct Object_140CFA8B0 : Base_140CFA8B0
{
    int n558;                                   // 0x558
    int n55C;                                   // 0x55C
    float f560;                                 // 0x560
    float f564;                                 // 0x564
    float f568;                                 // 0x568
    bool b56C;                                  // 0x56C
    String_140035890 tDisplayName;              // 0x570
    String_140035890 tText;                     // 0x598
    Range_140CFA8B0 tRange;                     // 0x5C0
    char unknown0x5E0[0x618 - 0x5E0];
    void* p618;                                 // 0x618
    Pair_140CFA8B0 t620;                        // 0x620
    void* p630;                                 // 0x630
    void* p638;                                 // 0x638
    void* p640;                                 // 0x640

    __forceinline Object_140CFA8B0(void* a, void* b) : Base_140CFA8B0(a, b)
    {
        pVtbl = g_0000000141799C98;
        n558 = 2;
        n55C = 0;
        f560 = 0.25f;
        f564 = 1.0f;
        f568 = 1.0f;
        b56C = true;
        sub_000000014005CDA0(&tDisplayName, "ValueDisplay", 12);
        String_140035890* pText = &tText;
        pText->nSize = 0;
        pText->pData = pText->aBuffer;
        pText->nCapacity = 0x800000000000000Full;
        pText->pData[0] = 0;
        tRange.p00 = nullptr;
        tRange.p08 = nullptr;
        tRange.n10 = -1;
        tRange.p18 = nullptr;
        p618 = nullptr;
        t620 = Pair_140CFA8B0();
        p630 = nullptr;
        p638 = nullptr;
        p640 = nullptr;
    }
};

// 0x0000000140CFA8B0
Object_140CFA8B0* sub_0000000140CFA8B0(void* pUnused, void* a, void* b)
{
    void* p = ((Allocator_140682150*)((char*)&g_0000000141A87F18))->Allocate(0x648, 4);
    return p ? new (p) Object_140CFA8B0(a, b) : nullptr;
}
