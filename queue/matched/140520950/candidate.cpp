int sub_000000014054A860();   // 0x000000014054A860

struct List_140520950
{
    char unk0x00[0x20];
    int* pBegin;                            // 0x20
    int* pEnd;                              // 0x28
};

struct Slot_140520950
{
    char unk0x00[0x20];
    List_140520950* pList;                  // 0x20
};

struct Owner_140520950
{
    Slot_140520950* pBegin;                 // 0x00
    Slot_140520950* pEnd;                   // 0x08
};

// Returns how many entries the current slot's list holds, or 0 when the slot is out of range or empty.
// 0x0000000140520950
unsigned long long sub_0000000140520950(Owner_140520950* pOwner)
{
    unsigned int nIndex = sub_000000014054A860();
    if (nIndex < (unsigned long long)(pOwner->pEnd - pOwner->pBegin))
    {
        List_140520950* pList = pOwner->pBegin[nIndex].pList;
        if (pList)
            return pList->pEnd - pList->pBegin;
    }
    return 0;
}
