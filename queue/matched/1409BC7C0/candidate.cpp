#include <intrin.h>

struct Resource_1409BC690
{
    void* pVtable;
    void* pData;                            // 0x08
};
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

struct View_1409BC7C0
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
struct Object_1409BC7C0
{
    char unk0x000[0x58];
    void* pTracker;                         // 0x058
    char unk0x060[0x80];
    unsigned long long nDirtyTables;        // 0x0E0
    char unk0x0E8[0x20];
    Table_1409BC6E0* pTables;               // 0x108
    char unk0x110[0x8];
    void** ppHandles;                       // 0x118

    void sub_00000001409BC7C0(unsigned int nTable, unsigned int nRange, unsigned int nFirst, unsigned int nCount, View_1409BC7C0* const* ppViews);
};

// Copies the views' handles into the table's range, marks the table dirty and tracks the views' resources.
// 0x00000001409BC7C0
void Object_1409BC7C0::sub_00000001409BC7C0(unsigned int nTable, unsigned int nRange, unsigned int nFirst, unsigned int nCount, View_1409BC7C0* const* ppViews)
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
