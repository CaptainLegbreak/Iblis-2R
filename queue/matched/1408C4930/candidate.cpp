// Move constructor of a string with a 0x30B-character buffer of its own (the capacity's top bit marks that buffer): takes
// over the other string's heap storage, leaving it on its own buffer, or copies the text when the other string is
// on its own buffer.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

struct String_1408C4930
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x30C];                       // 0x18

    String_1408C4930(String_1408C4930&& other);
};

// 0x00000001408C4930
String_1408C4930::String_1408C4930(String_1408C4930&& other)
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 15;
    bNotOwned = 1;
    aBuffer[0] = 0;
    char* pOther = other.pData;
    if (!other.bNotOwned)
    {
        pData = pOther;
        bNotOwned = 0;
        nSize = other.nSize;
        nCapacity = other.nCapacity;
        other.nCapacity = 0x30B;
        other.bNotOwned = 1;
    }
    else
    {
        unsigned long long nLength = other.nSize;
        nCapacity = 0x30B;
        bNotOwned = 1;
        sub_000000014005CEC0((String_14005CEC0*)this, nLength);
        if (nLength)
            memcpy(pData, pOther, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
}
