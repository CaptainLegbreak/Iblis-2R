// Collects the flags of every object linked to one slot of this object's group: looks this object up in its owner's
// shared link table (holding a reference meanwhile) and ORs together the 32-bit word at the aligned offset 0x160 of
// each linked object; 0 when the object has no table or the slot has no links.
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// the invalid index
extern unsigned int g_0000000141D38140;   // 0x0000000141D38140

struct LinkEntry_1410813E0
{
    void* pKey;                             // 0x00
    char pad08[0x10];
    unsigned int* pSlots;                   // 0x18
    unsigned int nSlots;                    // 0x20
    char pad24[0x04];
};

struct LinkGroup_1410813E0
{
    char pad00[0x08];
    unsigned int* pMembers;                 // 0x08
    unsigned int nMembers;                  // 0x10
    char pad14[0x14];
};

struct LinkTable_1410813E0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    char pad0C[0x1C];
    LinkGroup_1410813E0* pGroups;           // 0x28
    char pad30[0x18];
    LinkEntry_1410813E0* pEntries;          // 0x48
    unsigned int nEntries;                  // 0x50
};

struct Owner_1410813E0
{
    char pad000[0x150];
    LinkTable_1410813E0* pLinks;            // 0x150
};

struct Object_1410813E0
{
    char pad000[0x188];
    Owner_1410813E0* pOwner;                // 0x188

    unsigned int sub_00000001410813E0(unsigned int nSlot);
};

static inline unsigned int AlignedWord_1410813E0(void* pObject)
{
    return *(unsigned int*)(((unsigned long long)pObject + 0x163) & ~3ull);
}

// 0x00000001410813E0
unsigned int Object_1410813E0::sub_00000001410813E0(unsigned int nSlot)
{
    unsigned int nFlags = 0;
    if (!pOwner)
        return nFlags;
    LinkTable_1410813E0* pTable = pOwner->pLinks;
    if (!pTable)
        return nFlags;
    _InterlockedIncrement(&pTable->nRefs);

    unsigned int nFound = 0xFFFFFFFF;
    for (unsigned int i = 0; i < pTable->nEntries; ++i)
    {
        if (pTable->pEntries[i].pKey == this)
        {
            nFound = i;
            break;
        }
    }
    unsigned int nInvalid = g_0000000141D38140;
    if (nFound != nInvalid)
    {
        LinkEntry_1410813E0* pEntries = pTable->pEntries;
        if (nSlot < pEntries[nFound].nSlots)
        {
            unsigned int nGroup = pEntries[nFound].pSlots[nSlot];
            if (nGroup != nInvalid)
            {
                LinkGroup_1410813E0* pGroup = &pTable->pGroups[nGroup];
                for (unsigned int j = 0; j < pGroup->nMembers; ++j)
                {
                    unsigned int nMember = pGroup->pMembers[j];
                    if (nMember != nInvalid)
                        nFlags |= AlignedWord_1410813E0(pEntries[nMember].pKey);
                }
            }
        }
    }

    if (_InterlockedExchangeAdd(&pTable->nRefs, -1) == 1)
    {
        pTable->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pTable, 0);
        else
            sub_00000001407E3030(pTable, 0);
    }
    return nFlags;
}
