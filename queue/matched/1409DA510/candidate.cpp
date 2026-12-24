struct sub_00000001409DA510_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
};

struct sub_00000001409DA510_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409DA510
void sub_00000001409DA510(sub_00000001409DA510_Object* pObject, void* pTarget, void* pValue)
{
    sub_00000001409DA510_Command* pCommand = static_cast<sub_00000001409DA510_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 0xB;
    pCommand->nSize = 0x18;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
}
