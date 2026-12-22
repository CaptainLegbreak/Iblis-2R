// 0x000000014094B790  resize an array of 0x210-byte entries: destroy the tail, or grow (half again plus 8) and
// construct the new entries; false when the storage cannot grow
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct Object_140932020
{
    unsigned char aData[0x130];
    Object_140932020();   // 0x0000000140932020
};
struct Inner_14092A8B0
{
    unsigned char aData[0x218 - 0x180];
    Inner_14092A8B0();   // 0x000000014092A390
};

struct Entry_14094B790
{
    int n00 = 0;                        // 0x00
    int n04;
    int n08 = -1;                       // 0x08
    char pad0C[0xC];
    void* p18 = nullptr;                // 0x18
    int n20 = 0;                        // 0x20
    int n24 = -1;                       // 0x24
    bool b28 = false;                   // 0x28
    char pad29[7];
    bool b30 = false;                   // 0x30
    char pad31[7];
    Object_140932020 tObject;           // 0x38
    char pad168[0x178 - 0x168];
    Inner_14092A8B0 tInner;             // 0x178
    char pad210[0x210 - 0x178 - sizeof(Inner_14092A8B0)];
};

struct Owner_140943FD0;
void sub_0000000140943FD0(Owner_140943FD0* pOwner, int nNewCount, unsigned int nOldCount);   // 0x0000000140943FD0
struct TripleArray_14094E480;
bool sub_000000014094E480(TripleArray_14094E480* pArray, unsigned int nCount);   // 0x000000014094E480

struct Array_14094B790
{
    Entry_14094B790* pData;             // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    bool Reserve(unsigned int nCount)
    {
        unsigned int nNew;
        if (nCapacity == 0)
            nNew = nCount;
        else
        {
            if (nCount <= nCapacity)
                return true;
            nNew = nCount == 0 ? 8 : nCount + 8 + nCount / 2;
            if (nNew < nCount)
                return false;
        }
        return sub_000000014094E480(reinterpret_cast<TripleArray_14094E480*>(this), nNew);
    }

    bool sub_000000014094B790(unsigned int nCount);
};

// 0x000000014094B790
bool Array_14094B790::sub_000000014094B790(unsigned int nCount)
{
    unsigned int nOld = nSize;
    if (nCount < nOld)
        sub_0000000140943FD0(reinterpret_cast<Owner_140943FD0*>(pData), nCount, nOld);
    else if (nCount > nOld)
    {
        if (!Reserve(nCount))
            return false;
        Entry_14094B790* pEnd = &pData[nCount];
        for (long long i = static_cast<int>(nOld - nCount); i < 0; ++i)
            ::new (static_cast<void*>(&pEnd[i])) Entry_14094B790;
    }
    nSize = nCount;
    return true;
}
