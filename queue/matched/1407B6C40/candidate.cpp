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

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_1407B6C40(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Encodes a byte buffer as upper-case hex digits.
// 0x00000001407B6C40
String_140035890* sub_00000001407B6C40(String_140035890* pResult, const Bytes_1407B6C40* pBytes)
{
    DroppedBuffer_1407B6C40(3);
    String_140035890* pString = pResult;
    pString->pData = pString->aBuffer;
    pString->nSize = 0;
    pString->nCapacity = 0x800000000000000FULL;
    pString->aBuffer[0] = '\0';
    sub_000000014005CEC0(pString, pBytes->nSize * 2);
    static const char aDigits[] = "0123456789ABCDEF";
    for (unsigned long long i = 0; i < pBytes->nSize; ++i)
    {
        unsigned char nByte = pBytes->pData[i];
        PushBack_1407B6C40(pString, aDigits[nByte >> 4]);
        PushBack_1407B6C40(pString, aDigits[nByte & 0xF]);
    }
    return pString;
}
