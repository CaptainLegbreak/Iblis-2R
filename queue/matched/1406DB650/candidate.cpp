// The lists of entities waiting to be destroyed (EnTT-style 32-bit entities: 20-bit index, 12-bit version).
struct PendingList_1406DB650
{
    unsigned int* pData;            // 0x00
    unsigned long long nCount;      // 0x08
    char unk0x10[0x18];
};

// The pending lists, as the verified 0x1406DC120 unit declares them.
struct Entry_1406DC120;
struct Vector_1406DC120
{
    Entry_1406DC120* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
extern Vector_1406DC120 g_0000000141BBC180;   // 0x0000000141BBC180

inline PendingList_1406DB650* begin(Vector_1406DC120& v) { return reinterpret_cast<PendingList_1406DB650*>(v.pData); }
inline PendingList_1406DB650* end(Vector_1406DC120& v) { return reinterpret_cast<PendingList_1406DB650*>(v.pData) + v.nSize; }

struct Registry_1406DB650
{
    char unk0x00[0x30];
    unsigned int* pEntitiesBegin;   // 0x30
    unsigned int* pEntitiesEnd;     // 0x38
    char unk0x40[0x20];
    unsigned int nFree;             // 0x60, head of the free list

    bool Valid(unsigned int nEntity) const
    {
        const unsigned long long nIndex = nEntity & 0xFFFFF;
        return nIndex < (unsigned long long)(pEntitiesEnd - pEntitiesBegin) && pEntitiesBegin[nIndex] == nEntity;
    }
    void Release(unsigned int nEntity)
    {
        const unsigned int nIndex = nEntity & 0xFFFFF;
        pEntitiesBegin[nIndex] = ((nEntity & 0xFFF00000) + 0x100000) | nFree;
        nFree = nIndex;
    }
};

void sub_00000001405339A0(void* pPool, int nHandle);   // 0x00000001405339A0
struct Object_1406DB5D0;   // each pending list, as the verified 0x1406DB5D0 unit names it
void sub_00000001406DB5D0(Object_1406DB5D0* pThis);   // 0x00000001406DB5D0

// Destroys every pending entity that is still valid (its components first, then its slot goes back to the free list
// with the next version), then empties the pending lists.
// 0x00000001406DB650
void sub_00000001406DB650(Registry_1406DB650* pRegistry)
{
    for (PendingList_1406DB650& tList : g_0000000141BBC180)
    {
        for (unsigned int* p = tList.pData, *pEnd = tList.pData + tList.nCount; p != pEnd; ++p)
        {
            const unsigned int nEntity = *p;
            if (pRegistry->Valid(nEntity))
            {
                sub_00000001405339A0(pRegistry, nEntity);
                pRegistry->Release(nEntity);
            }
        }
    }
    for (PendingList_1406DB650& tList : g_0000000141BBC180)
        sub_00000001406DB5D0(reinterpret_cast<Object_1406DB5D0*>(&tList));
    g_0000000141BBC180.nSize = 0;
}
