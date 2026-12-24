struct sub_00000001409D9AB0_Command
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned int nValue;
};

struct sub_00000001409D9AB0_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D9AB0
void sub_00000001409D9AB0(sub_00000001409D9AB0_Object* pObject, void* pTarget, unsigned int nValue)
{
    sub_00000001409D9AB0_Command* pCommand = static_cast<sub_00000001409D9AB0_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 0x31;
    pCommand->nSize = 0x18;
    pCommand->pTarget = pTarget;
    pCommand->nValue = nValue;
}
