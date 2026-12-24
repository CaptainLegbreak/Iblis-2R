struct sub_00000001409D8880_Block
{
    float aValues[10];
};

struct sub_00000001409D8880_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
    sub_00000001409D8880_Block block;
};

struct sub_00000001409D8880_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D8880
void sub_00000001409D8880(sub_00000001409D8880_Object* pObject, void* pTarget, void* pValue, const sub_00000001409D8880_Block* pBlock)
{
    sub_00000001409D8880_Command* pCommand = static_cast<sub_00000001409D8880_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x40, 8));
    pCommand->nType = 3;
    pCommand->nSize = 0x40;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
    pCommand->block = *pBlock;
}
