struct Unit_140295D10 {
    int type;
};

int IsA(void* pObject, int nType);   // 0x0000000140273980

// 0x0000000140295D10
bool sub_0000000140295D10(Unit_140295D10* pItem)
{
    if (!pItem || pItem->type != 4)
        return false;
    return IsA(pItem, 0x16) || IsA(pItem, 4)
        || IsA(pItem, 0x26) || IsA(pItem, 0x38)
        || IsA(pItem, 9) || IsA(pItem, 0x29);
}
