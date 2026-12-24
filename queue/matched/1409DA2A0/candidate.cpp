struct sub_00000001409DA2A0_Command
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned int nValue;
};

struct sub_00000001409DA2A0_Target
{
    unsigned char aUnknown00[4];
    unsigned char bState;
};

struct sub_00000001409DA2A0_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409DA2A0
void sub_00000001409DA2A0(sub_00000001409DA2A0_Object* pObject, sub_00000001409DA2A0_Target* pTarget, unsigned int nValue)
{
    if (pTarget->bState == 1)
    {
        sub_00000001409DA2A0_Command* pCommand = static_cast<sub_00000001409DA2A0_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x18, 8));
        pCommand->nType = 0x38;
        pCommand->nSize = 0x18;
        pCommand->pTarget = pTarget;
        pCommand->nValue = nValue;
    }
}
