#include <intrin.h>

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_140111C30
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

struct Shared_1405976D0
{
    unsigned char pad00[0xC4];
    volatile long nRefs;            // 0xC4
};

struct Vec2_1405976D0
{
    float x;
    float y;
};

struct Pair_1405976D0
{
    int a;
    int b;
};

struct Block64_1405976D0
{
    float a[16];
};

struct RefPtr_1405976D0
{
    Shared_1405976D0* p;

    RefPtr_1405976D0(const RefPtr_1405976D0& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
};

struct Name_1405976D0
{
    String_140035890 tString;       // 0x00
    char aRest[0xD0 - 0x40];        // 0x28 (the larger local buffer)

    Name_1405976D0(const Name_1405976D0& tOther)
    {
        sub_0000000140111C30(&tString, reinterpret_cast<const View_140111C30*>(&tOther.tString));
    }
};

struct Record_1405976D0
{
    RefPtr_1405976D0 tShared;       // 0x000
    int n08;                        // 0x008
    Pair_1405976D0 t0C;             // 0x00C
    Name_1405976D0 tName;           // 0x018
    Block64_1405976D0 tBlock;       // 0x0D0
    unsigned char n110;             // 0x110
    Vec2_1405976D0 v114;            // 0x114
    int n11C;                       // 0x11C
    Vec2_1405976D0 v120;            // 0x120
    int n128;                       // 0x128

    Record_1405976D0(const Record_1405976D0& tOther);
};

// Copy-constructs the record: shares the referenced object (one more reference), copies the name and the rest.
// 0x00000001405976D0
Record_1405976D0::Record_1405976D0(const Record_1405976D0& tOther)
    : tShared(tOther.tShared), n08(tOther.n08), t0C(tOther.t0C), tName(tOther.tName), tBlock(tOther.tBlock),
      n110(tOther.n110), v114(tOther.v114), n11C(tOther.n11C), v120(tOther.v120), n128(tOther.n128)
{
}
