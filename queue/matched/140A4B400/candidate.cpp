struct sub_0000000140A4B400_Result
{
    short nState;
    int nValue;

    sub_0000000140A4B400_Result() : nState(0), nValue(0) {}
};

struct sub_0000000140A4B400_Command
{
    int nType;
    int nSize;
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

struct sub_0000000140A4B400_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[0x24];
    bool bActive;
    unsigned char aUnknown45[0x27];
    bool bPending;

    sub_0000000140A4B400_Result sub_0000000140A4B400();
};

// 0x0000000140A4B400
sub_0000000140A4B400_Result sub_0000000140A4B400_Object::sub_0000000140A4B400()
{
    sub_0000000140A4B400_Command* pCommand = static_cast<sub_0000000140A4B400_Command*>(((Arena_140A3AA20*)aBuffer)->Allocate(8, 8));
    sub_0000000140A4B400_Result result;
    pCommand->nType = 0;
    pCommand->nSize = 8;
    bActive = false;
    bPending = false;
    return result;
}
