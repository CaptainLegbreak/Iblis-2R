struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0

// A string with its first N bytes in place; the top bit of its capacity marks storage it does not own.
template <unsigned long long N>
struct FixedString : String_140035890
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
        sub_000000014005CEC0(this, 0);
        pData[0] = '\0';
        nSize = 0;
    }
};

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
// iblis: differs the same object under the type this unit uses
extern const char g_0000000141737100[];   // 0x0000000141737100

struct Object_1404E2380
{
    char aData[0x18C0];

    Object_1404E2380();   // 0x00000001404E2380
};

struct Names_1404E2180
{
    FixedString<32> tFirst;                 // 0x000
    FixedString<32> tSecond;                // 0x038
    FixedString<32> tThird;                 // 0x070
    FixedString<32> tFourth;                // 0x0A8
    FixedString<32> tFifth;                 // 0x0E0
    FixedString<32> tSixth;                 // 0x118
};

struct Base_1404E2180
{
    const void* pVtbl;                      // 0x0000
    char unk0x08[0x160];

    __forceinline Base_1404E2180(void* pFirst, void* pSecond)
    {
        Object_14066E350(this, pFirst, pSecond);
        pVtbl = g_0000000141737100;
    }
};

struct Object_1404E2180 : Base_1404E2180
{
    bool b168;                              // 0x0168
    void* p170;                             // 0x0170
    void* p178;                             // 0x0178
    Object_1404E2380 tTexts;                // 0x0180
    Names_1404E2180 tNames;                 // 0x1A40

    Object_1404E2180(void* pFirst, void* pSecond);
};

// The constructor of an object over the base 0x14066E350 makes, with six long texts and six short names, all empty.
// 0x00000001404E2180
Object_1404E2180::Object_1404E2180(void* pFirst, void* pSecond) : Base_1404E2180(pFirst, pSecond), b168(false), p170(nullptr), p178(nullptr)
{
}
