// 0x00000001408D9E60  resize an array of 0x210-byte entries: destroy the tail, or grow (half again plus 8) and
// construct the new entries; false when the storage cannot grow
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct Object_1408C07B0
{
    unsigned char aData[0x130];
    Object_1408C07B0();   // 0x00000001408C07B0
};
struct Inner_1408B92E0
{
    unsigned char aData[0x218 - 0x180];
    Inner_1408B92E0();   // 0x00000001408B8DC0
};

struct Handle_1408D9E60
{
    void* p;                            // 0x00
    int n08;                            // 0x08
    int n0C;                            // 0x0C

    Handle_1408D9E60() : p(nullptr), n08(0), n0C(-1) {}
};

struct Entry_1408D9E60
{
    int n00 = 0;                        // 0x00
    int n04;
    int n08 = -1;                       // 0x08
    char pad0C[0xC];
    Handle_1408D9E60 tHandle;           // 0x18
    bool b28 = false;                   // 0x28
    char pad29[7];
    bool b30 = false;                   // 0x30
    char pad31[7];
    Object_1408C07B0 tObject;           // 0x38
    char pad168[0x178 - 0x168];
    Inner_1408B92E0 tInner;             // 0x178
    char pad210[0x210 - 0x178 - sizeof(Inner_1408B92E0)];
};

struct Owner_1408D26A0;
void sub_00000001408D26A0(Owner_1408D26A0* pOwner, int nNewCount, unsigned int nOldCount);   // 0x00000001408D26A0
struct TripleArray_1408DCB50;
bool sub_00000001408DCB50(TripleArray_1408DCB50* pArray, unsigned int nCount);   // 0x00000001408DCB50

struct Array_1408D9E60
{
    Entry_1408D9E60* pData;             // 0x00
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
        return sub_00000001408DCB50(reinterpret_cast<TripleArray_1408DCB50*>(this), nNew);
    }

    bool sub_00000001408D9E60(unsigned int nCount);
};

// 0x00000001408D9E60
bool Array_1408D9E60::sub_00000001408D9E60(unsigned int nCount)
{
    unsigned int nOld = nSize;
    if (nCount < nOld)
        sub_00000001408D26A0(reinterpret_cast<Owner_1408D26A0*>(pData), nCount, nOld);
    else if (nCount > nOld)
    {
        if (!Reserve(nCount))
            return false;
        Entry_1408D9E60* pEnd = pData + nCount;
        for (int i = static_cast<int>(nOld - nCount); i < 0; ++i)
        {
            Entry_1408D9E60* p = &pEnd[i];
            if (p)
                ::new (p) Entry_1408D9E60;
        }
    }
    nSize = nCount;
    return true;
}
