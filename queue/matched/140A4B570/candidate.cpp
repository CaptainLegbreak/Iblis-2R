struct sub_0000000140A4B570_Block
{
    float aValues[10];
};

struct sub_0000000140A4B570_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
    sub_0000000140A4B570_Block block;
};

struct sub_0000000140A4B570_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4B570
void sub_0000000140A4B570(sub_0000000140A4B570_Object* pObject, void* pTarget, void* pValue, const sub_0000000140A4B570_Block* pBlock)
{
    sub_0000000140A4B570_Command* pCommand = static_cast<sub_0000000140A4B570_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x40, 8));
    pCommand->nType = 3;
    pCommand->nSize = 0x40;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
    pCommand->block = *pBlock;
}
