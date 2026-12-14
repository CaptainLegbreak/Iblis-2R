struct SlotArray_14032CD90 {
    unsigned long long aSlots[8];
    unsigned long long* begin() { return aSlots; }
    unsigned long long* end() { return aSlots + 8; }
};

struct Slots_14032CD90 {
    unsigned long long nHeader;
    SlotArray_14032CD90 tSlots;
};

struct ItemData_14032CD90 {
    unsigned char reserved[0xD0];
    Slots_14032CD90* pSlots;
};

struct Unit_14032CD90 {
    int type;
    unsigned char reserved[12];
    ItemData_14032CD90* data;
};

static unsigned long long* FindSlot(unsigned long long* pBegin, unsigned long long* pEnd, unsigned long long nValue)
{
    for (; pBegin != pEnd; ++pBegin)
        if (*pBegin == nValue)
            break;
    return pBegin;
}

// 0x000000014032CD90
int sub_000000014032CD90(unsigned long long nValue, Unit_14032CD90* pItem)
{
    Slots_14032CD90* pSlots = pItem->data->pSlots;
    if (!pSlots || pItem->type != 4)
        return -1;
    SlotArray_14032CD90* pArrayObj = &pSlots->tSlots;
    if (!pArrayObj)
        return -1;
    unsigned long long* pArray = pArrayObj->begin();
    int nCount = (int)(FindSlot(pArray, pArrayObj->end(), 0xFFFFFFFFull) - pArray);
    if (nCount <= 0)
        return -1;
    unsigned long long* pEnd = pArray + nCount;
    unsigned long long* pFound = FindSlot(pArray, pEnd, nValue);
    if (pFound == pEnd)
        return -1;
    return (int)(pFound - pArray);
}
