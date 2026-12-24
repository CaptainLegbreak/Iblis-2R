struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct Bytes_140746F30
{
    const unsigned char* pData;     // 0x00
    unsigned long long nSize;       // 0x08
};


static __forceinline void PushBack_140746F30(String_1400357E0* pString, char c)
{
    unsigned long long nNewSize = pString->nSize + 1;
    pString->reserve(nNewSize);
    pString->pData[pString->nSize] = c;
    pString->pData[nNewSize] = '\0';
    pString->nSize = nNewSize;
}

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140746F30(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Encodes a byte buffer as upper-case hex digits.
// 0x0000000140746F30
String_1400357E0* sub_0000000140746F30(String_1400357E0* pResult, const Bytes_140746F30* pBytes)
{
    DroppedBuffer_140746F30(3);
    String_1400357E0* pString = pResult;
    pString->pData = pString->aBuffer;
    pString->nSize = 0;
    pString->nCapacity = 0x800000000000000FULL;
    pString->aBuffer[0] = '\0';
    pString->reserve(pBytes->nSize * 2);
    static const char aDigits[] = "0123456789ABCDEF";
    for (unsigned long long i = 0; i < pBytes->nSize; ++i)
    {
        unsigned char nByte = pBytes->pData[i];
        PushBack_140746F30(pString, aDigits[nByte >> 4]);
        PushBack_140746F30(pString, aDigits[nByte & 0xF]);
    }
    return pString;
}
