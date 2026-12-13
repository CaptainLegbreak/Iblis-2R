int sub_00000001405B9330();   // 0x00000001405B9330

struct List_14058F320
{
    char unk0x00[0x20];
    int* pBegin;                            // 0x20
    int* pEnd;                              // 0x28
};

struct Slot_14058F320
{
    char unk0x00[0x20];
    List_14058F320* pList;                  // 0x20
};

struct Owner_14058F320
{
    Slot_14058F320* pBegin;                 // 0x00
    Slot_14058F320* pEnd;                   // 0x08
};

// Returns how many entries the current slot's list holds, or 0 when the slot is out of range or empty.
// 0x000000014058F320
unsigned long long sub_000000014058F320(Owner_14058F320* pOwner)
{
    unsigned int nIndex = sub_00000001405B9330();
    if (nIndex < (unsigned long long)(pOwner->pEnd - pOwner->pBegin))
    {
        List_14058F320* pList = pOwner->pBegin[nIndex].pList;
        if (pList)
            return pList->pEnd - pList->pBegin;
    }
    return 0;
}
