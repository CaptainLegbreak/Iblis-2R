// Trims the child array to its size, then prepares each child with the context and remembers where the
// children of kinds 0x19 and 0x1A sit.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Array_1407E61B0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0
struct Kind_1407ECE20
{
    char unk0x00[0x50];
    int nKind;                              // 0x50
};
struct Child_1407ECE20
{
    char unk0x00[0x18];
    Kind_1407ECE20* pKind;                  // 0x18
};
void sub_00000001407ECEF0(Child_1407ECE20* pChild, void* pContext);   // 0x00000001407ECEF0
struct Owner_1407ECE20
{
    char unk0x00[0x10];
    unsigned int nIndex19;                  // 0x10
    unsigned int nIndex1A;                  // 0x14
    char unk0x18[0x08];
    Array_1407E61B0 tChildren;              // 0x20
};
// 0x00000001407ECE20
void sub_00000001407ECE20(Owner_1407ECE20* pOwner, void* pContext)
{
    Array_1407E61B0* pChildren = &pOwner->tChildren;
    unsigned int nSize = pChildren->nSize;
    if (!nSize)
    {
        if (pChildren->pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pChildren->pData, 0);
            else
                sub_00000001407E3030(pChildren->pData, 0);
            pChildren->pData = nullptr;
        }
    }
    else if (nSize == pChildren->nCapacity || sub_00000001407E61B0(pChildren, nSize))
    {
        pChildren->nSize = nSize;
    }
    for (unsigned int i = 0; i < pChildren->nSize; ++i)
    {
        Child_1407ECE20** ppChildren = static_cast<Child_1407ECE20**>(pChildren->pData);
        sub_00000001407ECEF0(ppChildren[i], pContext);
        int nKind = static_cast<Child_1407ECE20**>(pChildren->pData)[i]->pKind->nKind;
        if (nKind == 0x19)
            pOwner->nIndex19 = i;
        else if (nKind == 0x1A)
            pOwner->nIndex1A = i;
    }
}
