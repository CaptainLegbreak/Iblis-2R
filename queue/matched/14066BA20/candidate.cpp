// The lists of entities waiting to be destroyed (EnTT-style 32-bit entities: 20-bit index, 12-bit version).
struct PendingList_14066BA20
{
    unsigned int* pData;            // 0x00
    unsigned long long nCount;      // 0x08
    char unk0x10[0x18];
};

// The pending lists, as the verified 0x14066C4F0 unit declares them.
struct Entry_14066C4F0;
struct Vector_14066C4F0
{
    Entry_14066C4F0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
extern Vector_14066C4F0 g_0000000141ACCF70;   // 0x0000000141ACCF70

inline PendingList_14066BA20* begin(Vector_14066C4F0& v) { return reinterpret_cast<PendingList_14066BA20*>(v.pData); }
inline PendingList_14066BA20* end(Vector_14066C4F0& v) { return reinterpret_cast<PendingList_14066BA20*>(v.pData) + v.nSize; }

struct Registry_14066BA20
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

void sub_00000001404C5100(void* pPool, int nHandle);   // 0x00000001404C5100
struct Object_14066B9A0;   // each pending list, as the verified 0x14066B9A0 unit names it
void sub_000000014066B9A0(Object_14066B9A0* pThis);   // 0x000000014066B9A0

// Destroys every pending entity that is still valid (its components first, then its slot goes back to the free list
// with the next version), then empties the pending lists.
// 0x000000014066BA20
void sub_000000014066BA20(Registry_14066BA20* pRegistry)
{
    for (PendingList_14066BA20& tList : g_0000000141ACCF70)
    {
        for (unsigned int* p = tList.pData, *pEnd = tList.pData + tList.nCount; p != pEnd; ++p)
        {
            const unsigned int nEntity = *p;
            if (pRegistry->Valid(nEntity))
            {
                sub_00000001404C5100(pRegistry, nEntity);
                pRegistry->Release(nEntity);
            }
        }
    }
    for (PendingList_14066BA20& tList : g_0000000141ACCF70)
        sub_000000014066B9A0(reinterpret_cast<Object_14066B9A0*>(&tList));
    g_0000000141ACCF70.nSize = 0;
}
