// Looks the key up through 0x1413F7190 in the table at +0x18 and returns the value it finds; -1 without a table (or
// when nothing is found).

struct sub_00000001413BED60_Object
{
    char _unk0x00[0x18];
    void* pTable;                                    // +0x18
};

void sub_00000001413F7190(void* pTable, int* pValue, void* pKey);   // 0x00000001413F7190

// 0x00000001413BED60
int sub_00000001413BED60(sub_00000001413BED60_Object* pObject, void* pKey)
{
    int nValue = -1;
    if (pObject->pTable)
    {
        sub_00000001413F7190(pObject->pTable, &nValue, pKey);
    }

    return nValue;
}
