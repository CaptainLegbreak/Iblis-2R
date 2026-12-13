struct sub_0000000140AF52D0_Table
{
    char unk0x00[0x30];     // +0x00
    int* pIndices;          // +0x30
};

struct sub_0000000140AF52D0_Object
{
    char unk0x00[0x168];                    // +0x00
    sub_0000000140AF52D0_Table* pTable;     // +0x168
    int nIndex;                             // +0x170
};

void sub_0000000140AF5260(sub_0000000140AF52D0_Object* pObject);   // 0x0000000140AF5260

// 0x0000000140AF52D0
int sub_0000000140AF52D0(sub_0000000140AF52D0_Object* pObject)
{
    sub_0000000140AF5260(pObject);
    int* pIndices = pObject->pTable->pIndices;
    int nIndex = pObject->nIndex;
    return pIndices[pIndices[nIndex] + nIndex];
}
