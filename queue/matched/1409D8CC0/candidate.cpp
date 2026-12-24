struct sub_00000001409D8CC0_Command
{
    int nType;
    int nSize;
};

struct sub_00000001409D8CC0_State
{
    void* pUnknown00;
    int nUnknown08;
    short nUnknown0C;

    sub_00000001409D8CC0_State() : pUnknown00(nullptr), nUnknown08(0), nUnknown0C(0) {}
};

struct sub_00000001409D8CC0_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[0xA0 - 0x40];
    sub_00000001409D8CC0_State state;
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D8CC0
void sub_00000001409D8CC0(sub_00000001409D8CC0_Object* pObject)
{
    sub_00000001409D8CC0_Command* pCommand = static_cast<sub_00000001409D8CC0_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(8, 8));
    pCommand->nType = 0xD;
    pCommand->nSize = 8;
    pObject->state = sub_00000001409D8CC0_State();
}
