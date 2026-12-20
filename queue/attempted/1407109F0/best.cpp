struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0xA0];             // 0x18
};

struct View_140111C30
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

struct StringArray_1407109F0
{
    String_140035890* pData;        // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit: pData is the local buffer
    String_140035890 aLocal[16];    // 0x18
};

// Copy-constructs the arrays [pFirst, pLast) into the raw storage at pDest.
// 0x00000001407109F0
void sub_00000001407109F0(void* pContext, const StringArray_1407109F0* pFirst, const StringArray_1407109F0* pLast, StringArray_1407109F0* pDest)
{
    for (unsigned long long i = 0; pFirst + i != pLast; ++i)
    {
        StringArray_1407109F0* pArray = &pDest[i];
        const StringArray_1407109F0* pSource = &pFirst[i];
        pArray->nSize = 0;
        pArray->pData = pArray->aLocal;
        pArray->nCapacity = 0x8000000000000010ull;

        const String_140035890* pBegin = pSource->pData;
        const String_140035890* pEnd = pBegin + pSource->nSize;
        unsigned long long nCount = pEnd - pBegin;
        if (nCount)
        {
            String_140035890* pData = pArray->pData;
            if (nCount > 16)
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
                pData = (String_140035890*)pAllocator->Allocate(nCount * sizeof(String_140035890), 16);
                pArray->pData = pData;
                pArray->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
            }
            for (const String_140035890* pString = pBegin; pString != pEnd; ++pString, ++pData)
                sub_0000000140111C30(pData, (const View_140111C30*)pString);
            pArray->nSize = nCount;
        }
    }
}
