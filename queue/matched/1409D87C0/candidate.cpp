struct sub_00000001409D87C0_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
};

struct sub_00000001409D87C0_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D87C0
void sub_00000001409D87C0(sub_00000001409D87C0_Object* pObject, void* pTarget, void* pValue)
{
    sub_00000001409D87C0_Command* pCommand = static_cast<sub_00000001409D87C0_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 5;
    pCommand->nSize = 0x18;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
}
