struct sub_00000001409DA3D0_Command
{
    int nType;
    int nSize;
    void* pTarget;
    bool bValue;
};

struct sub_00000001409DA3D0_Source
{
    unsigned char aUnknown00[8];
    void* pTarget;
};

struct sub_00000001409DA3D0_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409DA3D0
void sub_00000001409DA3D0(sub_00000001409DA3D0_Object* pObject, const sub_00000001409DA3D0_Source* pSource, bool bValue)
{
    sub_00000001409DA3D0_Command* pCommand = static_cast<sub_00000001409DA3D0_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 0x3B;
    pCommand->nSize = 0x18;
    pCommand->pTarget = pSource->pTarget;
    pCommand->bValue = bValue;
}
