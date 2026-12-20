#include <new>

struct Entry_1407EA320
{
    unsigned char a[0xc];
};

// An array of 0xc-byte entries in hook-allocated storage; nCount (+0x0C) is how many entries the storage holds.
struct TripleArray_1407EA320
{
    Entry_1407EA320* pData;     // 0x00
    unsigned int nUsed;         // 0x08
    unsigned int nCount;        // 0x0C

    TripleArray_1407EA320& operator=(const TripleArray_1407EA320& other)
    {
        if (this != &other)
            Assign(other);
        return *this;
    }

    void Assign(const TripleArray_1407EA320& other);
};

bool sub_00000001407EA320(TripleArray_1407EA320* pArray, unsigned int nCount);   // 0x00000001407EA320

// Copies the other array's entries into this one, growing the storage when it is too small.
inline void TripleArray_1407EA320::Assign(const TripleArray_1407EA320& other)
{
    Entry_1407EA320* pDest = pData;
    Entry_1407EA320* pSource = other.pData;
    unsigned int nSource = other.nUsed;
    if (pSource == pDest)
        return;
    nUsed = 0;
    if (!pSource || !nSource)
        return;
    if (nSource > nCount)
    {
        if (!sub_00000001407EA320(this, nSource))
            return;
        pDest = pData;
    }
    nUsed = nSource;
    for (unsigned int i = 0; i < nSource; ++i, ++pDest)
        new (pDest) Entry_1407EA320(pSource[i]);
}

struct Record_14093CC40
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    TripleArray_1407EA320 tEntries;     // 0x10
    int n20;                            // 0x20
    short n24;                          // 0x24
    unsigned char n26;                  // 0x26
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    void* p30;                          // 0x30
    void* p38;                          // 0x38

    Record_14093CC40& operator=(const Record_14093CC40& other);
};

// 0x000000014093CC40
Record_14093CC40& Record_14093CC40::operator=(const Record_14093CC40& other) = default;
