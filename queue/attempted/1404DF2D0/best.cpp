#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_1404D54C0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

String_140035890* sub_00000001404D54C0(String_140035890* pString, const View_1404D54C0* pView);   // 0x00000001404D54C0

struct String_1404D4C60
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x3D];                       // 0x18

    String_1404D4C60(String_1404D4C60&& other);   // 0x00000001404D4C60
};

struct Array_1404DF2D0
{
    String_1404D4C60* pData;                       // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nMinimum)
    {
        if (nMinimum > nCapacity)
        {
            unsigned long long nGrow = nCapacity >> 1;
            if (nCapacity + nGrow < nMinimum)
                nGrow = nMinimum - nCapacity;
            unsigned long long nNewCapacity = nCapacity + nGrow;
            nCapacity = nNewCapacity;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            String_1404D4C60* pNew = (String_1404D4C60*)pAllocator->Allocate(nNewCapacity * sizeof(String_1404D4C60), 0x10);
            String_1404D4C60* pOut = pNew;
            String_1404D4C60* pEnd = pData + nCount;
            for (String_1404D4C60* pIn = pData; pIn != pEnd; ++pIn, ++pOut)
                ::new (pOut) String_1404D4C60(static_cast<String_1404D4C60&&>(*pIn));
            pEnd = pData + nCount;
            for (String_1404D4C60* pIn = pData; pIn != pEnd; ++pIn)
            {
                if ((long long)(pIn->nCapacity | (unsigned long long)pIn->bNotOwned << 63) >= 0)
                {
                    void* pMemory = pIn->pData;
                    sub_0000000140BB4BD0()->Free(pMemory);
                }
            }
            if (!bNotOwned)
            {
                void* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            bNotOwned = 0;
            pData = pNew;
        }
    }
};

// Appends a copy of *pValue, which may be one of the array's own entries (it is found again after the array grows).
// 0x00000001404DF2D0
void sub_00000001404DF2D0(Array_1404DF2D0* pArray, const String_1404D4C60* pValue)
{
    String_1404D4C60* pOldData = pArray->pData;
    long long nIndex = pValue - pOldData;
    if (pArray->nCount == pArray->nCapacity)
        pArray->Reserve(pArray->nCapacity + 1);
    String_1404D4C60* pData = pArray->pData;
    if ((unsigned long long)nIndex < pArray->nCount)
        pValue = pData + nIndex;
    sub_00000001404D54C0((String_140035890*)(pData + pArray->nCount), (const View_1404D54C0*)pValue);
    ++pArray->nCount;
}
