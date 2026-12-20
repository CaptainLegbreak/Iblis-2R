extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with a 96-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct String_1408FF8A0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x60];                 // 0x18

    String_1408FF8A0(String_1408FF8A0&& tOther);
};

// Takes the other string's heap storage, or copies its text when it lives in its inline buffer.
// 0x00000001408FF8A0
String_1408FF8A0::String_1408FF8A0(String_1408FF8A0&& tOther)
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 15;
    bLocal = 1;
    aBuffer[0] = 0;
    char* pText = tOther.pData;
    if (!tOther.bLocal)
    {
        pData = pText;
        bLocal = 0;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.nCapacity = 0x5f;
        tOther.bLocal = 1;
    }
    else
    {
        unsigned long long n = tOther.nSize;
        nCapacity = 0x5f;
        sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), n);
        if (n)
            memcpy(pData, pText, n);
        pData[n] = 0;
        nSize = n;
    }
}
