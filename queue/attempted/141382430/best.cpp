struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

// A record of three strings among plain fields (0xA0 bytes).
struct Record_141382430
{
    int n0;                                     // 0x00
    String_000000014005D060 tFirst;             // 0x08
    int n30;                                    // 0x30
    short n34;                                  // 0x34
    int n38;                                    // 0x38
    String_000000014005D060 tSecond;            // 0x40
    int n68;                                    // 0x68
    short n6C;                                  // 0x6C
    String_000000014005D060 tThird;             // 0x70
    int n98;                                    // 0x98

    Record_141382430(Record_141382430&& other) = default;
};

void sub_0000000141382AF0(Record_141382430* pFirst, Record_141382430* pLast);   // 0x0000000141382AF0
void sub_0000000141382B90(Record_141382430* pThis, const Record_141382430* pOther);   // 0x0000000141382B90

#include <new>
#include <utility>

struct RecordVector_141382430
{
    Record_141382430* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Record_141382430* pNew = (Record_141382430*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Record_141382430), 0x10);
            Record_141382430* pDest = pNew;
            for (Record_141382430* p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
                new (pDest++) Record_141382430(std::move(*p));
            sub_0000000141382AF0(pData, pData + nSize);
            if (!bNotOwned)
            {
                Record_141382430* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    void PushBack(const Record_141382430* pValue);
};

// Appends a copy of *pValue, which may point into the vector itself.
// 0x0000000141382430
void RecordVector_141382430::PushBack(const Record_141382430* pValue)
{
    unsigned long long nIndex = pValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Record_141382430* pSlot = pData + nSize;
    const Record_141382430* pSource = pValue;
    if (nIndex < nSize)
        pSource = pData + nIndex;
    sub_0000000141382B90(pSlot, pSource);
    ++nSize;
}
