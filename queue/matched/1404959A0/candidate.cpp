struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

// A string with its first N bytes in place; the top bit of its capacity marks storage it does not own.
template <unsigned long long N>
struct FixedString : String_1400357E0
{
    char aMore[N - 0x10];                   // 0x28

    __forceinline FixedString()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
        nCapacity = N - 1;
        bNotOwned = 1;
        this->reserve(0);
        pData[0] = '\0';
        nSize = 0;
    }
};

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the same object under the type this unit uses
extern const char g_000000014164A558[];   // 0x000000014164A558

struct Object_140495BA0
{
    char aData[0x18C0];

    Object_140495BA0();   // 0x0000000140495BA0
};

struct Names_1404959A0
{
    FixedString<32> tFirst;                 // 0x000
    FixedString<32> tSecond;                // 0x038
    FixedString<32> tThird;                 // 0x070
    FixedString<32> tFourth;                // 0x0A8
    FixedString<32> tFifth;                 // 0x0E0
    FixedString<32> tSixth;                 // 0x118
};

struct Base_1404959A0
{
    const void* pVtbl;                      // 0x0000
    char unk0x08[0x160];

    __forceinline Base_1404959A0(void* pFirst, void* pSecond)
    {
        Object_1405FEA10(this, pFirst, pSecond);
        pVtbl = g_000000014164A558;
    }
};

struct Object_1404959A0 : Base_1404959A0
{
    bool b168;                              // 0x0168
    void* p170;                             // 0x0170
    void* p178;                             // 0x0178
    Object_140495BA0 tTexts;                // 0x0180
    Names_1404959A0 tNames;                 // 0x1A40

    Object_1404959A0(void* pFirst, void* pSecond);
};

// The constructor of an object over the base 0x1405FEA10 makes, with six long texts and six short names, all empty.
// 0x00000001404959A0
Object_1404959A0::Object_1404959A0(void* pFirst, void* pSecond) : Base_1404959A0(pFirst, pSecond), b168(false), p170(nullptr), p178(nullptr)
{
}
