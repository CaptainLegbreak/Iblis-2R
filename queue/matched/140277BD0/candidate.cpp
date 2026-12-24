// iblis: std:c++17
#include <new>
#include <cstring>

struct Record_140277BD0
{
    short aValues[3];
};

struct Array;
void sub_0000000140277430(Array* self, unsigned long long required);   // 0x0000000140277430

// An array: the top bit of its capacity says the storage is not owned.
struct Array_140277BD0
{
    Record_140277BD0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Record_140277BD0* begin() { return pData; }
    Record_140277BD0* end() { return pData + nSize; }

    Record_140277BD0* Erase(Record_140277BD0* pFirst, Record_140277BD0* pLast)
    {
        if (pFirst != pLast)
        {
            long long nTail = end() - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(Record_140277BD0));
            nSize = (pFirst + nTail) - pData;
        }
        return pFirst;
    }

    void Resize(unsigned long long nNewSize)
    {
        if (nNewSize < nSize)
        {
            Erase(pData + nNewSize, end());
        }
        else if (nNewSize > nSize)
        {
            sub_0000000140277430((Array*)this, nNewSize);
            Record_140277BD0* pLast = pData + nNewSize;
            for (Record_140277BD0* p = pData + nSize; p != pLast; ++p)
                new (p) Record_140277BD0();
            nSize = nNewSize;
        }
    }
};

struct Loader_140277BD0
{
    void* pUnknown00;                       // 0x00
    Array_140277BD0* pRecords;              // 0x08

    Record_140277BD0* sub_0000000140277BD0(const unsigned long long& nCount);
};

// Sizes the array for the given number of records and returns their storage.
// 0x0000000140277BD0
Record_140277BD0* Loader_140277BD0::sub_0000000140277BD0(const unsigned long long& nCount)
{
    pRecords->Resize(nCount);
    return pRecords->pData;
}
