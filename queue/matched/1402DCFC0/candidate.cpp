// iblis: std:c++17
struct String_1400357E0
{
    char* pData;   // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];   // 0x18

    void Reserve(unsigned long long nCapacity);   // 0x000000014005CEA0

    void SetSize(unsigned long long nNewSize)
    {
        pData[nNewSize] = '\0';
        nSize = nNewSize;
    }

    void PushBack(char nChar)
    {
        unsigned long long nNewSize = nSize + 1;
        Reserve(nNewSize);
        pData[nSize] = nChar;
        SetSize(nNewSize);
    }
};

struct StringBuf_1402DCFC0
{
    void* pVtable;   // 0x00
    char* pReadBegin;   // 0x08
    char* pReadCur;   // 0x10
    char* p18;   // 0x18
    char* pWriteBegin;   // 0x20
    char* pWriteCur;   // 0x28
    char* p30;   // 0x30
    String_1400357E0 tString;   // 0x38

    void SetPositions(long long nReadPos, long long nWritePos);   // 0x00000001402DD6E0
    int Overflow(int nChar);
};

// 0x00000001402DCFC0
int StringBuf_1402DCFC0::Overflow(int nChar)
{
    if (nChar != -1)
    {
        unsigned long long nWritten = pWriteCur - pWriteBegin;
        if (nWritten > tString.nSize)
            tString.SetSize(nWritten);
        tString.PushBack((char)nChar);
        SetPositions(pReadCur - pReadBegin, pWriteCur - pWriteBegin + 1);
    }
    return nChar;
}
