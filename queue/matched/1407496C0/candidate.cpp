// Move constructor of a string with a 0x31-character buffer of its own (the capacity's top bit marks that buffer): takes
// over the other string's heap storage, leaving it on its own buffer, or copies the text when the other string is
// on its own buffer.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

struct String_1407496C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                       // 0x18

    String_1407496C0(String_1407496C0&& other);
};

// 0x00000001407496C0
String_1407496C0::String_1407496C0(String_1407496C0&& other)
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
        other.nCapacity = 0x31;
        other.bNotOwned = 1;
    }
    else
    {
        unsigned long long nLength = other.nSize;
        nCapacity = 0x31;
        bNotOwned = 1;
        ((String_1400357E0*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pOther, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
}
