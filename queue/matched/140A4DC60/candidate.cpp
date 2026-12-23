struct sub_0000000140A4DC60_Command
{
    int nType;
    int nSize;
    void* pTarget;
    int nValueA;
    int nValueB;
    void* pValue;
    int nValueC;
};

struct sub_0000000140A4DC60_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4DC60
void sub_0000000140A4DC60(sub_0000000140A4DC60_Object* pObject, void* pTarget, int nValueA, int nValueB, void* pValue, int nValueC)
{
    sub_0000000140A4DC60_Command* pCommand = static_cast<sub_0000000140A4DC60_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x28, 8));
    pCommand->nType = 0x27;
    pCommand->nSize = 0x28;
    pCommand->pTarget = pTarget;
    pCommand->nValueA = nValueA;
    pCommand->nValueB = nValueB;
    pCommand->pValue = pValue;
    pCommand->nValueC = nValueC;
}
