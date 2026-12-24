#include <new>

struct Entry_140779200
{
    unsigned char a[0xc];
};

// An array of 0xc-byte entries in hook-allocated storage; nCount (+0x0C) is how many entries the storage holds.
struct TripleArray_140779200
{
    Entry_140779200* pData;     // 0x00
    unsigned int nUsed;         // 0x08
    unsigned int nCount;        // 0x0C

    TripleArray_140779200& operator=(const TripleArray_140779200& other)
    {
        if (this != &other)
            Assign(other);
        return *this;
    }

    void Assign(const TripleArray_140779200& other);
};

bool sub_0000000140779200(TripleArray_140779200* pArray, unsigned int nCount);   // 0x0000000140779200

// Copies the other array's entries into this one, growing the storage when it is too small.
inline void TripleArray_140779200::Assign(const TripleArray_140779200& other)
{
    Entry_140779200* pDest = pData;
    Entry_140779200* pSource = other.pData;
    unsigned int nSource = other.nUsed;
    if (pSource == pDest)
        return;
    nUsed = 0;
    if (!pSource || !nSource)
        return;
    if (nSource > nCount)
    {
        if (!sub_0000000140779200(this, nSource))
            return;
        pDest = pData;
    }
    nUsed = nSource;
    for (unsigned int i = 0; i < nSource; ++i, ++pDest)
        new (pDest) Entry_140779200(pSource[i]);
}

struct Record_1408CB3D0
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    TripleArray_140779200 tEntries;     // 0x10
    int n20;                            // 0x20
    short n24;                          // 0x24
    unsigned char n26;                  // 0x26
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    void* p30;                          // 0x30
    void* p38;                          // 0x38

    Record_1408CB3D0& operator=(const Record_1408CB3D0& other);
};

// 0x00000001408CB3D0
Record_1408CB3D0& Record_1408CB3D0::operator=(const Record_1408CB3D0& other) = default;
