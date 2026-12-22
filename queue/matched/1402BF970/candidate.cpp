// iblis: std:c++17
#include <new>
#include <cstring>

struct Record_1402BF970
{
    short aValues[3];
};

struct Array;
void sub_00000001402BF260(Array* self, unsigned long long required);   // 0x00000001402BF260

// An array: the top bit of its capacity says the storage is not owned.
struct Array_1402BF970
{
    Record_1402BF970* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Record_1402BF970* begin() { return pData; }
    Record_1402BF970* end() { return pData + nSize; }

    Record_1402BF970* Erase(Record_1402BF970* pFirst, Record_1402BF970* pLast)
    {
        if (pFirst != pLast)
        {
            long long nTail = end() - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(Record_1402BF970));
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
            sub_00000001402BF260((Array*)this, nNewSize);
            Record_1402BF970* pLast = pData + nNewSize;
            for (Record_1402BF970* p = pData + nSize; p != pLast; ++p)
                new (p) Record_1402BF970();
            nSize = nNewSize;
        }
    }
};

struct Loader_1402BF970
{
    void* pUnknown00;                       // 0x00
    Array_1402BF970* pRecords;              // 0x08

    Record_1402BF970* sub_00000001402BF970(const unsigned long long& nCount);
};

// Sizes the array for the given number of records and returns their storage.
// 0x00000001402BF970
Record_1402BF970* Loader_1402BF970::sub_00000001402BF970(const unsigned long long& nCount)
{
    pRecords->Resize(nCount);
    return pRecords->pData;
}
