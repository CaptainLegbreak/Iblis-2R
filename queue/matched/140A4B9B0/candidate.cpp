struct sub_0000000140A4B9B0_Command
{
    int nType;
    int nSize;
};

struct sub_0000000140A4B9B0_State
{
    void* pUnknown00;
    int nUnknown08;
    short nUnknown0C;

    sub_0000000140A4B9B0_State() : pUnknown00(nullptr), nUnknown08(0), nUnknown0C(0) {}
};

struct sub_0000000140A4B9B0_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[0xA0 - 0x40];
    sub_0000000140A4B9B0_State state;
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4B9B0
void sub_0000000140A4B9B0(sub_0000000140A4B9B0_Object* pObject)
{
    sub_0000000140A4B9B0_Command* pCommand = static_cast<sub_0000000140A4B9B0_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(8, 8));
    pCommand->nType = 0xD;
    pCommand->nSize = 8;
    pObject->state = sub_0000000140A4B9B0_State();
}
