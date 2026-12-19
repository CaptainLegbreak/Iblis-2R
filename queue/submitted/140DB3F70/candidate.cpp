void sub_0000000140DB6C40(void* pTarget, int nFirst, int nKind, int nValue);   // 0x0000000140DB6C40

struct Table_140DB3F70
{
    bool bCounted;                  // 0x00
    char _unk0x1[0x3];
    int nCount;                     // 0x04
    char _unk0x8[0x18];
    void* pEntries;                 // 0x20
};

struct Object_140DB3F70
{
    char _unk0x0[0x50];
    Table_140DB3F70* pTable;        // 0x50
};

// 0x0000000140DB3F70
int sub_0000000140DB3F70(Object_140DB3F70* pObject, void* pTarget)
{
    Table_140DB3F70* pTable = pObject->pTable;
    if (pTable)
    {
        if (pTarget)
        {
            if (pTable->bCounted)
                return 0;
            sub_0000000140DB6C40(pTarget, 0, 0x20, 0x28);
            if (pTable->pEntries)
                sub_0000000140DB6C40(pTarget, 0, 0x20, pTable->nCount * 8);
            pTable->bCounted = true;
            return 0;
        }
        sub_0000000140DB6C40(pTarget, 0, 0x20, 0x28);
        if (pTable->pEntries)
            sub_0000000140DB6C40(pTarget, 0, 0x20, pTable->nCount * 8);
        pTable->bCounted = false;
    }
    return 0;
}
