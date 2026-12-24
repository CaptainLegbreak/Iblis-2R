struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

// A record of three strings among plain fields (0xA0 bytes).
struct Record_1412F3BE0
{
    int n0;                                     // 0x00
    String_000000014005D040 tFirst;             // 0x08
    int n30;                                    // 0x30
    short n34;                                  // 0x34
    int n38;                                    // 0x38
    String_000000014005D040 tSecond;            // 0x40
    int n68;                                    // 0x68
    short n6C;                                  // 0x6C
    String_000000014005D040 tThird;             // 0x70
    int n98;                                    // 0x98

    Record_1412F3BE0(Record_1412F3BE0&& other) = default;
};

void sub_00000001412F4300(Record_1412F3BE0* pFirst, Record_1412F3BE0* pLast);   // 0x00000001412F4300
void sub_00000001412F43A0(Record_1412F3BE0* pThis, const Record_1412F3BE0* pOther);   // 0x00000001412F43A0

#include <new>
#include <utility>

struct RecordVector_1412F3BE0
{
    Record_1412F3BE0* pData;                    // 0x00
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
            Record_1412F3BE0* pNew = (Record_1412F3BE0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Record_1412F3BE0), 0x10);
            Record_1412F3BE0* pDest = pNew;
            for (Record_1412F3BE0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
                new (pDest++) Record_1412F3BE0(std::move(*p));
            sub_00000001412F4300(pData, pData + nSize);
            if (!bNotOwned)
            {
                Record_1412F3BE0* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    void PushBack(const Record_1412F3BE0* pValue);
};

// Appends a copy of *pValue, which may point into the vector itself.
// 0x00000001412F3BE0
void RecordVector_1412F3BE0::PushBack(const Record_1412F3BE0* pValue)
{
    unsigned long long nIndex = pValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Record_1412F3BE0* pSlot = pData + nSize;
    const Record_1412F3BE0* pSource = pValue;
    if (nIndex < nSize)
        pSource = pData + nIndex;
    sub_00000001412F43A0(pSlot, pSource);
    ++nSize;
}
