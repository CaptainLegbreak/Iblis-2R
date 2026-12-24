// Collects the flags of every object linked to one slot of this object's group: looks this object up in its owner's
// shared link table (holding a reference meanwhile) and ORs together the 32-bit word at the aligned offset 0x160 of
// each linked object; 0 when the object has no table or the slot has no links.
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// the invalid index
extern unsigned int g_0000000141C48F60;   // 0x0000000141C48F60

struct LinkEntry_140FFD110
{
    void* pKey;                             // 0x00
    char pad08[0x10];
    unsigned int* pSlots;                   // 0x18
    unsigned int nSlots;                    // 0x20
    char pad24[0x04];
};

struct LinkGroup_140FFD110
{
    char pad00[0x08];
    unsigned int* pMembers;                 // 0x08
    unsigned int nMembers;                  // 0x10
    char pad14[0x14];
};

struct LinkTable_140FFD110
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    char pad0C[0x1C];
    LinkGroup_140FFD110* pGroups;           // 0x28
    char pad30[0x18];
    LinkEntry_140FFD110* pEntries;          // 0x48
    unsigned int nEntries;                  // 0x50
};

struct Owner_140FFD110
{
    char pad000[0x150];
    LinkTable_140FFD110* pLinks;            // 0x150
};

struct Object_140FFD110
{
    char pad000[0x188];
    Owner_140FFD110* pOwner;                // 0x188

    unsigned int sub_0000000140FFD110(unsigned int nSlot);
};

static inline unsigned int AlignedWord_140FFD110(void* pObject)
{
    return *(unsigned int*)(((unsigned long long)pObject + 0x163) & ~3ull);
}

// 0x0000000140FFD110
unsigned int Object_140FFD110::sub_0000000140FFD110(unsigned int nSlot)
{
    unsigned int nFlags = 0;
    if (!pOwner)
        return nFlags;
    LinkTable_140FFD110* pTable = pOwner->pLinks;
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
    unsigned int nInvalid = g_0000000141C48F60;
    if (nFound != nInvalid)
    {
        LinkEntry_140FFD110* pEntries = pTable->pEntries;
        if (nSlot < pEntries[nFound].nSlots)
        {
            unsigned int nGroup = pEntries[nFound].pSlots[nSlot];
            if (nGroup != nInvalid)
            {
                LinkGroup_140FFD110* pGroup = &pTable->pGroups[nGroup];
                for (unsigned int j = 0; j < pGroup->nMembers; ++j)
                {
                    unsigned int nMember = pGroup->pMembers[j];
                    if (nMember != nInvalid)
                        nFlags |= AlignedWord_140FFD110(pEntries[nMember].pKey);
                }
            }
        }
    }

    if (_InterlockedExchangeAdd(&pTable->nRefs, -1) == 1)
    {
        pTable->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pTable, 0);
        else
            sub_0000000140771F10(pTable, 0);
    }
    return nFlags;
}
