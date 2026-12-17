// iblis: std:c++17
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

void* sub_00000001407C3B00(unsigned long long nSize);   // 0x00000001407C3B00

struct String_140BC12E0
{
    union
    {
        char aBuffer[16];
        char* pData;
    };
    unsigned long long nSize;       // 0x10
    unsigned long long nReserved;   // 0x18

    const char* Data() const { return nReserved >= 16 ? pData : aBuffer; }
};

inline unsigned long long Growth_140BC12E0(unsigned long long nRequested)
{
    const unsigned long long nMax = 0x7FFFFFFFFFFFFFFFull;
    unsigned long long nMasked = nRequested | 15;
    if (nMasked > nMax)
        return nMax;
    return nMasked;
}

// Copy-constructs a string (small strings live in the 16-byte buffer).
// 0x0000000140BC12E0
String_140BC12E0* sub_0000000140BC12E0(String_140BC12E0* pThis, const String_140BC12E0* pOther)
{
    pThis->nSize = 0;
    pThis->nReserved = 0;
    const unsigned long long nSize = pOther->nSize;
    const char* pSource = pOther->Data();
    unsigned long long nCapacity;
    if (nSize < 16)
    {
        memcpy(pThis->aBuffer, pSource, 16);
        nCapacity = 15;
    }
    else
    {
        nCapacity = Growth_140BC12E0(nSize);
        char* pNew = (char*)sub_00000001407C3B00(nCapacity + 1);
        pThis->pData = pNew;
        memcpy(pNew, pSource, nSize + 1);
    }
    pThis->nSize = nSize;
    pThis->nReserved = nCapacity;
    return pThis;
}
