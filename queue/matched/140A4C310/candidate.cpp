struct sub_0000000140A4C310_Command
{
    int nType;
    int nSize;
    void* pTarget;
    int nValueA;
    int nValueB;
    void* pValue;
    int nValueC;
};

struct sub_0000000140A4C310_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4C310
void sub_0000000140A4C310(sub_0000000140A4C310_Object* pObject, void* pTarget, int nValueA, int nValueB, void* pValue, int nValueC)
{
    sub_0000000140A4C310_Command* pCommand = static_cast<sub_0000000140A4C310_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x28, 8));
    pCommand->nType = 0x28;
    pCommand->nSize = 0x28;
    pCommand->pTarget = pTarget;
    pCommand->nValueA = nValueA;
    pCommand->nValueB = nValueB;
    pCommand->pValue = pValue;
    pCommand->nValueC = nValueC;
}
