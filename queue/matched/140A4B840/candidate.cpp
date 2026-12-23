struct sub_0000000140A4B840_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
};

struct sub_0000000140A4B840_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4B840
void sub_0000000140A4B840(sub_0000000140A4B840_Object* pObject, void* pTarget, void* pValue)
{
    sub_0000000140A4B840_Command* pCommand = static_cast<sub_0000000140A4B840_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 0xB;
    pCommand->nSize = 0x18;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
}
