extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// Blizzard's string: text, length, 63-bit capacity with a flag for text kept in the 16-byte local buffer.
struct String_1404DF170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_1404DF170(String_1404DF170&& tOther);
};

// Move constructor: takes over heap text (leaving the source marked as a 0x1FF local buffer), or copies local text.
// 0x00000001404DF170
String_1404DF170::String_1404DF170(String_1404DF170&& tOther)
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 15;
    bLocal = 1;
    *pData = 0;
    char* pText = tOther.pData;
    if (!tOther.bLocal)
    {
        pData = pText;
        bLocal = 0;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.nCapacity = 0x1FF;
        tOther.bLocal = 1;
    }
    else
    {
        unsigned long long n = tOther.nSize;
        nCapacity = 0x1FF;
        sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), n);
        if (n)
            memcpy(pData, pText, n);
        pData[n] = 0;
        nSize = n;
    }
}
