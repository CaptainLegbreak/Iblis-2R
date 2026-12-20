extern "C" unsigned long long strlen(const char* pString);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct String_14005CEC0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with room for N - 1 characters in itself (the capacity's top bit: the text is in aBuffer).
template <unsigned long long N>
struct FixedString_140C7C460
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[N];                // 0x18

    FixedString_140C7C460(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        *pData = 0;
        nCapacity = 0x8000000000000000ull | (N - 1);
        unsigned long long nLength = strlen(pText);
        sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};

struct Settings_140C7C460
{
    bool b00;                               // 0x00
    FixedString_140C7C460<0x100> tString08; // 0x08
    FixedString_140C7C460<0x20> tString120; // 0x120
    FixedString_140C7C460<0x100> tString158;// 0x158
    FixedString_140C7C460<0x100> tString270;// 0x270
    FixedString_140C7C460<0x100> tString388;// 0x388
    unsigned long long n4A0;                // 0x4A0

    Settings_140C7C460();
};

// 0x0000000140C7C460
Settings_140C7C460::Settings_140C7C460()
    : b00(false), tString08(""), tString120(""), tString158(""), tString270(""), tString388(""), n4A0(0)
{
}
