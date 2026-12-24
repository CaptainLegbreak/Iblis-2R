#include <intrin.h>

struct Resource_1409BC690
{
    void* pVtable;
    void* pData;                            // 0x08
};
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

struct View_1409BD350
{
    void* pVtable;
    char unk0x08[0x8];
    void* pHandle;                          // 0x10
    char unk0x18[0x20];
    Resource_1409BC690* pRef;               // 0x38
};
struct Range_1409BC6E0
{
    int nKind;                              // 0x00
    int unk0x04;
    int nOffset;                            // 0x08
    int unk0x0C;
};
struct Table_1409BC6E0
{
    Range_1409BC6E0* pRanges;               // 0x00
    void* unk0x08;
    int nBase;                              // 0x10
};
struct Object_1409BD350
{
    char unk0x000[0x38];
    void* pTracker;                         // 0x038
    char unk0x040[0xF8];
    unsigned long long nDirtyTables;        // 0x138
    char unk0x140[0x20];
    Table_1409BC6E0* pTables;               // 0x160
    char unk0x168[0x8];
    void** ppHandles;                       // 0x170

    void sub_00000001409BD350(unsigned int nTable, unsigned int nRange, unsigned int nFirst, unsigned int nCount, View_1409BD350* const* ppViews);
};

// Copies the views' handles into the table's range, marks the table dirty and tracks the views' resources.
// 0x00000001409BD350
void Object_1409BD350::sub_00000001409BD350(unsigned int nTable, unsigned int nRange, unsigned int nFirst, unsigned int nCount, View_1409BD350* const* ppViews)
{
    const Table_1409BC6E0& tTable = pTables[nTable];
    void** ppTo = &ppHandles[tTable.pRanges[nRange].nOffset + tTable.nBase + nFirst];
    for (unsigned int i = 0; i < nCount; ++i)
        ppTo[i] = ppViews[i]->pHandle;
    nDirtyTables |= 1ull << nTable;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Resource_1409BC690* pRef = ppViews[i]->pRef;
        if (pRef && pRef->pData)
            sub_00000001409ABE20(pTracker, pRef);
    }
}
