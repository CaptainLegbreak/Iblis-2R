struct String_14005CEC0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit set while the inline buffer is in use
};
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with an inline buffer of N characters, constructed empty.
template <unsigned long long N> struct InlineString_140C2FD60
{
    String_14005CEC0 tString;                   // 0x00
    char aInline[N + 1];                        // 0x18

    __forceinline InlineString_140C2FD60()
    {
        tString.pData = aInline;
        tString.nSize = 0;
        aInline[0] = 0;
        tString.nCapacity = 0x8000000000000000 | N;
        sub_000000014005CEC0(&tString, 0);
        tString.pData[0] = 0;
        tString.nSize = 0;
    }
};

struct Names_140C2FD60
{
    InlineString_140C2FD60<0xFF> tFirst;        // 0x000
    InlineString_140C2FD60<0xFF> tSecond;       // 0x118
    InlineString_140C2FD60<0x1F> tThird;        // 0x230

    Names_140C2FD60();
};

// Constructor: three empty strings with inline buffers of 255, 255 and 31 characters.
// 0x0000000140C2FD60
Names_140C2FD60::Names_140C2FD60()
{
}
