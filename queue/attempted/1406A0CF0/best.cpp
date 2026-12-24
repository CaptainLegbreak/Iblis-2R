struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0xA0];             // 0x18
};

struct View_1400F2880
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

struct StringArray_1406A0CF0
{
    String_1400357E0* pData;        // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit: pData is the local buffer
    String_1400357E0 aLocal[16];    // 0x18
};

// Copy-constructs the arrays [pFirst, pLast) into the raw storage at pDest.
// 0x00000001406A0CF0
void sub_00000001406A0CF0(void* pContext, const StringArray_1406A0CF0* pFirst, const StringArray_1406A0CF0* pLast, StringArray_1406A0CF0* pDest)
{
    for (unsigned long long i = 0; pFirst + i != pLast; ++i)
    {
        StringArray_1406A0CF0* pArray = &pDest[i];
        const StringArray_1406A0CF0* pSource = &pFirst[i];
        pArray->nSize = 0;
        pArray->pData = pArray->aLocal;
        pArray->nCapacity = 0x8000000000000010ull;

        const String_1400357E0* pBegin = pSource->pData;
        const String_1400357E0* pEnd = pBegin + pSource->nSize;
        unsigned long long nCount = pEnd - pBegin;
        if (nCount)
        {
            String_1400357E0* pData = pArray->pData;
            if (nCount > 16)
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
                pData = (String_1400357E0*)pAllocator->Allocate(nCount * sizeof(String_1400357E0), 16);
                pArray->pData = pData;
                pArray->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
            }
            for (const String_1400357E0* pString = pBegin; pString != pEnd; ++pString, ++pData)
                sub_00000001400F2880(pData, (const View_1400F2880*)pString);
            pArray->nSize = nCount;
        }
    }
}
