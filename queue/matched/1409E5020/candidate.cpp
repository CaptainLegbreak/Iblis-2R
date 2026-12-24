struct sub_00000001409E5020_Value
{
    void* pValue;
    unsigned char aUnknown08[8];
};

struct sub_00000001409E5020_Item
{
    unsigned char aUnknown00[8];
    sub_00000001409E5020_Value value;
};

struct sub_00000001409E5020_Descriptor
{
    int nType;
    unsigned char nKind;
    int nBase;
    unsigned char aUnknown0C[8];
};

struct sub_00000001409E5020_Table
{
    unsigned char aUnknown00[0x10];
    const unsigned char* pSlots;
    const sub_00000001409E5020_Descriptor* pDescriptors;
};

struct sub_00000001409E5020_Command
{
    int nType;
    int nSize;
    unsigned char nKind;
    int nOffset;
    unsigned int nCount;
    sub_00000001409E5020_Value* pValues;
};

struct sub_00000001409E5020_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[0x28];
    unsigned char aValueBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409E5020
void sub_00000001409E5020(sub_00000001409E5020_Object* pObject, const sub_00000001409E5020_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_00000001409E5020_Item* const* ppItems)
{
    const sub_00000001409E5020_Descriptor* pDescriptor = &pTable->pDescriptors[pTable->pSlots[nIndex] + nSlot];
    const int nType = pDescriptor->nType;
    sub_00000001409E5020_Command* pCommand = static_cast<sub_00000001409E5020_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x20, 8));
    pCommand->nType = nType;
    pCommand->nSize = 0x20;
    pCommand->nKind = pDescriptor->nKind;
    pCommand->nOffset = pDescriptor->nBase + nOffset;
    pCommand->nCount = nCount;
    sub_00000001409E5020_Value* pValues = static_cast<sub_00000001409E5020_Value*>(((Arena_1409C7D30*)(pObject->aValueBuffer))->Allocate(nCount * sizeof(sub_00000001409E5020_Value), 8));
    pCommand->pValues = pValues;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        pValues[i].pValue = ppItems[i]->value.pValue;
    }
}
