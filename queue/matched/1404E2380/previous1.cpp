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

struct Entry_1404E2380
{
    FixedString<1024> tText;                // 0x000
    unsigned short nLength;                 // 0x418

    __forceinline Entry_1404E2380() : nLength(0) {}
};

struct Object_1404E2380
{
    Entry_1404E2380 tFirst;                 // 0x0000
    Entry_1404E2380 tSecond;                // 0x0420
    Entry_1404E2380 tThird;                 // 0x0840
    Entry_1404E2380 tFourth;                // 0x0C60
    Entry_1404E2380 tFifth;                 // 0x1080
    Entry_1404E2380 tSixth;                 // 0x14A0

    Object_1404E2380();
};

// Constructs six empty texts of up to 1,023 characters.
// 0x00000001404E2380
Object_1404E2380::Object_1404E2380()
{
}
