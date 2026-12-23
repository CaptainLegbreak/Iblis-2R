struct sub_0000000140A4C1D0_Command
{
    int nType;
    int nSize;
    float fValueA;
    float fValueB;
};

struct sub_0000000140A4C1D0_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4C1D0
void sub_0000000140A4C1D0(sub_0000000140A4C1D0_Object* pObject, float fValueA, float fValueB)
{
    sub_0000000140A4C1D0_Command* pCommand = static_cast<sub_0000000140A4C1D0_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x10, 8));
    pCommand->nType = 0x2D;
    pCommand->nSize = 0x10;
    pCommand->fValueA = fValueA;
    pCommand->fValueB = fValueB;
}
