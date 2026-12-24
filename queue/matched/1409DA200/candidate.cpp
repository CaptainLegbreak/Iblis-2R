struct sub_00000001409DA200_Command
{
    int nType;
    int nSize;
    int nValueA;
    int nValueB;
    int nValueC;
};

struct sub_00000001409DA200_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409DA200
void sub_00000001409DA200(sub_00000001409DA200_Object* pObject, int nValueA, int nValueB, int nValueC)
{
    sub_00000001409DA200_Command* pCommand = static_cast<sub_00000001409DA200_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 0x30;
    pCommand->nSize = 0x18;
    pCommand->nValueA = nValueA;
    pCommand->nValueB = nValueB;
    pCommand->nValueC = nValueC;
}
