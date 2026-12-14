struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the buffer is the inline one
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

// A string with an inline buffer of N bytes, set to the empty string.
template <unsigned long long N>
struct InlineString_140C7C590 : String_140035890
{
    char aBuffer[N];

    InlineString_140C7C590()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = '\0';
        nCapacity = 0x8000000000000000ull | (N - 1);
        sub_000000014005CEC0(this, 0);
        pData[0] = '\0';
        nSize = 0;
    }
};

struct Pair_140C7C590
{
    InlineString_140C7C590<17> tFirst;      // 0x00
    InlineString_140C7C590<64> tSecond;     // 0x30

    Pair_140C7C590();
};

// Constructor: both strings start empty.
// 0x0000000140C7C590
Pair_140C7C590::Pair_140C7C590()
{
}
