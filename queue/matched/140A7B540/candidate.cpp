struct sub_0000000140A7B540_Table
{
    char unk0x00[0x30];     // +0x00
    int* pIndices;          // +0x30
};

struct sub_0000000140A7B540_Object
{
    char unk0x00[0x168];                    // +0x00
    sub_0000000140A7B540_Table* pTable;     // +0x168
    int nIndex;                             // +0x170
};

void sub_0000000140A7B4D0(sub_0000000140A7B540_Object* pObject);   // 0x0000000140A7B4D0

// 0x0000000140A7B540
int sub_0000000140A7B540(sub_0000000140A7B540_Object* pObject)
{
    sub_0000000140A7B4D0(pObject);
    int* pIndices = pObject->pTable->pIndices;
    int nIndex = pObject->nIndex;
    return pIndices[pIndices[nIndex] + nIndex];
}
