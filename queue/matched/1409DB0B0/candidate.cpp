struct sub_00000001409DB0B0_Command
{
    int nType;
    int nSize;
    void* pTarget;
    bool bValue;
    unsigned char aPad00[0x3];
    int nValue;
};

struct sub_00000001409DB0B0_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409DB0B0
void sub_00000001409DB0B0(sub_00000001409DB0B0_Object* pObject, void* pTarget, bool bValue, int nValue)
{
    sub_00000001409DB0B0_Command* pCommand = static_cast<sub_00000001409DB0B0_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 0x36;
    pCommand->nSize = 0x18;
    pCommand->pTarget = pTarget;
    pCommand->bValue = bValue;
    pCommand->nValue = nValue;
}
