struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct Bytes_1407B6C40
{
    const unsigned char* pData;     // 0x00
    unsigned long long nSize;       // 0x08
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

static __forceinline void PushBack_1407B6C40(String_140035890* pString, char c)
{
    unsigned long long nNewSize = pString->nSize + 1;
    sub_000000014005CEC0(pString, nNewSize);
    pString->pData[pString->nSize] = c;
    pString->pData[nNewSize] = '\0';
    pString->nSize = nNewSize;
}

// Encodes a byte buffer as upper-case hex digits.
// 0x00000001407B6C40
String_140035890* sub_00000001407B6C40(String_140035890* pResult, const Bytes_1407B6C40* pBytes)
{
    pResult->pData = pResult->aBuffer;
    pResult->nSize = 0;
    pResult->nCapacity = 0x800000000000000FULL;
    pResult->aBuffer[0] = '\0';
    sub_000000014005CEC0(pResult, pBytes->nSize * 2);
    const char* pDigits = "0123456789ABCDEF";
    for (unsigned long long i = 0; i < pBytes->nSize; ++i)
    {
        unsigned char nByte = pBytes->pData[i];
        PushBack_1407B6C40(pResult, pDigits[nByte >> 4]);
        PushBack_1407B6C40(pResult, pDigits[nByte & 0xF]);
    }
    return pResult;
}
