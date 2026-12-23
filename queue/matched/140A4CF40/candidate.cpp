struct sub_0000000140A4CF40_Command
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned int nValue;
};

struct sub_0000000140A4CF40_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4CF40
void sub_0000000140A4CF40(sub_0000000140A4CF40_Object* pObject, void* pTarget, unsigned int nValue)
{
    sub_0000000140A4CF40_Command* pCommand = static_cast<sub_0000000140A4CF40_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 0x31;
    pCommand->nSize = 0x18;
    pCommand->pTarget = pTarget;
    pCommand->nValue = nValue;
}
