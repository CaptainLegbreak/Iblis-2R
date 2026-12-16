struct Unit_140295D10 {
    int type;
};

int sub_0000000140273980(void* pObject, int nType);   // 0x0000000140273980

// 0x0000000140295D10
bool sub_0000000140295D10(Unit_140295D10* pItem)
{
    if (!pItem || pItem->type != 4)
        return false;
    return sub_0000000140273980(pItem, 0x16) || sub_0000000140273980(pItem, 4)
        || sub_0000000140273980(pItem, 0x26) || sub_0000000140273980(pItem, 0x38)
        || sub_0000000140273980(pItem, 9) || sub_0000000140273980(pItem, 0x29);
}
