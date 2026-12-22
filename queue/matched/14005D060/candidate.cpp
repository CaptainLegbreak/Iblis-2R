// Move constructor of a string with a 16-byte inline buffer: takes over owned storage and leaves the source empty
// on its own buffer; storage the source does not own (top bit of the capacity word) is copied instead.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);
};

// 0x000000014005D060
String_000000014005D060::String_000000014005D060(String_000000014005D060&& other)
{
    if (!other.bNotOwned)
    {
        pData = other.pData;
        bNotOwned = 0;
        nSize = other.nSize;
        nCapacity = other.nCapacity;
        other.pData = other.aBuffer;
        other.nSize = 0;
        other.nCapacity = 15;
        other.bNotOwned = 1;
        other.pData[0] = 0;
    }
    else
    {
        sub_000000014005CDA0((String_140035890*)this, (const char*)other.pData, other.nSize);
    }
}
