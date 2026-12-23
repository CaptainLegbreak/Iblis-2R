struct sub_0000000140A57A90_Value
{
    float aValues[4];
};

struct sub_0000000140A57A90_Item
{
    unsigned char aUnknown00[8];
    sub_0000000140A57A90_Value value;
};

struct sub_0000000140A57A90_Descriptor
{
    int nType;
    unsigned char nKind;
    int nBase;
    unsigned char aUnknown0C[8];
};

struct sub_0000000140A57A90_Table
{
    unsigned char aUnknown00[0x10];
    const unsigned char* pSlots;
    const sub_0000000140A57A90_Descriptor* pDescriptors;
};

struct sub_0000000140A57A90_Command
{
    int nType;
    int nSize;
    unsigned char nKind;
    int nOffset;
    unsigned int nCount;
    sub_0000000140A57A90_Value* pValues;
};

struct sub_0000000140A57A90_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[0x28];
    unsigned char aValueBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A57A90
void sub_0000000140A57A90(sub_0000000140A57A90_Object* pObject, const sub_0000000140A57A90_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_0000000140A57A90_Item* const* ppItems)
{
    const sub_0000000140A57A90_Descriptor* pDescriptor = &pTable->pDescriptors[pTable->pSlots[nIndex] + nSlot];
    const int nType = pDescriptor->nType;
    sub_0000000140A57A90_Command* pCommand = static_cast<sub_0000000140A57A90_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x20, 8));
    pCommand->nType = nType;
    pCommand->nSize = 0x20;
    pCommand->nKind = pDescriptor->nKind;
    pCommand->nOffset = pDescriptor->nBase + nOffset;
    pCommand->nCount = nCount;
    sub_0000000140A57A90_Value* pValues = static_cast<sub_0000000140A57A90_Value*>(((Arena_140A3AA20*)(pObject->aValueBuffer))->Allocate(nCount * sizeof(sub_0000000140A57A90_Value), 8));
    pCommand->pValues = pValues;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        pValues[i] = ppItems[i]->value;
    }
}
