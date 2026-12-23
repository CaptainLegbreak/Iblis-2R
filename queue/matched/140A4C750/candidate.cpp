struct sub_0000000140A4C750_Command
{
    int nType;
    int nSize;
    int nValueA;
    int nValueB;
    int nValueC;
};

struct sub_0000000140A4C750_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4C750
void sub_0000000140A4C750(sub_0000000140A4C750_Object* pObject, int nValueA, int nValueB, int nValueC)
{
    sub_0000000140A4C750_Command* pCommand = static_cast<sub_0000000140A4C750_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 0x30;
    pCommand->nSize = 0x18;
    pCommand->nValueA = nValueA;
    pCommand->nValueB = nValueB;
    pCommand->nValueC = nValueC;
}
