struct sub_00000001409D88F0_Block
{
    float aValues[13];
};

struct sub_00000001409D88F0_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
    sub_00000001409D88F0_Block block;
};

struct sub_00000001409D88F0_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D88F0
void sub_00000001409D88F0(sub_00000001409D88F0_Object* pObject, void* pTarget, void* pValue, const sub_00000001409D88F0_Block* pBlock)
{
    sub_00000001409D88F0_Command* pCommand = static_cast<sub_00000001409D88F0_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x50, 8));
    pCommand->nType = 2;
    pCommand->nSize = 0x50;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
    pCommand->block = *pBlock;
}
