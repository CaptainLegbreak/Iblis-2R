struct sub_0000000140A4D0C0_Command
{
    int nType;
    int nSize;
    void* pTarget;
    bool bValue;
};

struct sub_0000000140A4D0C0_Source
{
    unsigned char aUnknown00[8];
    void* pTarget;
};

struct sub_0000000140A4D0C0_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4D0C0
void sub_0000000140A4D0C0(sub_0000000140A4D0C0_Object* pObject, const sub_0000000140A4D0C0_Source* pSource, bool bValue)
{
    sub_0000000140A4D0C0_Command* pCommand = static_cast<sub_0000000140A4D0C0_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x18, 8));
    pCommand->nType = 0x3B;
    pCommand->nSize = 0x18;
    pCommand->pTarget = pSource->pTarget;
    pCommand->bValue = bValue;
}
