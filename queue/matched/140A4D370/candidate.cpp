struct sub_0000000140A4D370_Command
{
    int nType;
    int nSize;
};

struct sub_0000000140A4D370_State
{
    void* pUnknown00;
    int nUnknown08;
    short nUnknown0C;

    sub_0000000140A4D370_State() : pUnknown00(nullptr), nUnknown08(0), nUnknown0C(0) {}
};

struct sub_0000000140A4D370_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[0x80 - 0x20];
    sub_0000000140A4D370_State state;
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4D370
void sub_0000000140A4D370(sub_0000000140A4D370_Object* pObject)
{
    sub_0000000140A4D370_Command* pCommand = static_cast<sub_0000000140A4D370_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(8, 8));
    pCommand->nType = 0xD;
    pCommand->nSize = 8;
    pObject->state = sub_0000000140A4D370_State();
}
