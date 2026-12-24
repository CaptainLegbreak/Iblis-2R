extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

// A string with a 128-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_140533B80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x80];                 // 0x18

    Inner_140533B80(Inner_140533B80&& tOther);
};

// Takes the other string's heap storage, or copies its text when it lives in its inline buffer.
// 0x0000000140488300
Inner_140533B80::Inner_140533B80(Inner_140533B80&& tOther)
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
        tOther.nCapacity = 0x7f;
        tOther.bLocal = 1;
    }
    else
    {
        unsigned long long n = tOther.nSize;
        nCapacity = 0x7f;
        (reinterpret_cast<String_1400357E0*>(this))->reserve(n);
        if (n)
            memcpy(pData, pText, n);
        pData[n] = 0;
        nSize = n;
    }
}
