struct Unit_14024ED50 {
    int type;
};

int IsA(void* pObject, int nType);   // 0x000000014022CD00

// 0x000000014024ED50
bool sub_000000014024ED50(Unit_14024ED50* pItem)
{
    if (!pItem || pItem->type != 4)
        return false;
    return IsA(pItem, 0x16) || IsA(pItem, 4)
        || IsA(pItem, 0x26) || IsA(pItem, 0x38)
        || IsA(pItem, 9) || IsA(pItem, 0x29);
}
