struct sub_00000001409D8710_Result
{
    short nState;
    int nValue;

    sub_00000001409D8710_Result() : nState(0), nValue(0) {}
};

struct sub_00000001409D8710_Command
{
    int nType;
    int nSize;
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

struct sub_00000001409D8710_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[0x24];
    bool bActive;
    unsigned char aUnknown45[0x27];
    bool bPending;

    sub_00000001409D8710_Result sub_00000001409D8710();
};

// 0x00000001409D8710
sub_00000001409D8710_Result sub_00000001409D8710_Object::sub_00000001409D8710()
{
    sub_00000001409D8710_Command* pCommand = static_cast<sub_00000001409D8710_Command*>(((Arena_1409C7D30*)aBuffer)->Allocate(8, 8));
    sub_00000001409D8710_Result result;
    pCommand->nType = 0;
    pCommand->nSize = 8;
    bActive = false;
    bPending = false;
    return result;
}
