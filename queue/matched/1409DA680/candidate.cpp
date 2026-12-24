struct sub_00000001409DA680_Command
{
    int nType;
    int nSize;
};

struct sub_00000001409DA680_State
{
    void* pUnknown00;
    int nUnknown08;
    short nUnknown0C;

    sub_00000001409DA680_State() : pUnknown00(nullptr), nUnknown08(0), nUnknown0C(0) {}
};

struct sub_00000001409DA680_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[0x80 - 0x20];
    sub_00000001409DA680_State state;
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409DA680
void sub_00000001409DA680(sub_00000001409DA680_Object* pObject)
{
    sub_00000001409DA680_Command* pCommand = static_cast<sub_00000001409DA680_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(8, 8));
    pCommand->nType = 0xD;
    pCommand->nSize = 8;
    pObject->state = sub_00000001409DA680_State();
}
