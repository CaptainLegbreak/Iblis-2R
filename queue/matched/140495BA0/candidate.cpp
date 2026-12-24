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

struct Entry_140495BA0
{
    FixedString<1024> tText;                // 0x000
    unsigned short nLength;                 // 0x418

    __forceinline Entry_140495BA0() : nLength(0) {}
};

struct Object_140495BA0
{
    Entry_140495BA0 tFirst;                 // 0x0000
    Entry_140495BA0 tSecond;                // 0x0420
    Entry_140495BA0 tThird;                 // 0x0840
    Entry_140495BA0 tFourth;                // 0x0C60
    Entry_140495BA0 tFifth;                 // 0x1080
    Entry_140495BA0 tSixth;                 // 0x14A0

    Object_140495BA0();
};

// Constructs six empty texts of up to 1,023 characters.
// 0x0000000140495BA0
Object_140495BA0::Object_140495BA0()
{
}
