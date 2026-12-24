struct sub_00000001409DAF70_Command
{
    int nType;
    int nSize;
    void* pTarget;
    int nValueA;
    int nValueB;
    void* pValue;
    int nValueC;
};

struct sub_00000001409DAF70_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409DAF70
void sub_00000001409DAF70(sub_00000001409DAF70_Object* pObject, void* pTarget, int nValueA, int nValueB, void* pValue, int nValueC)
{
    sub_00000001409DAF70_Command* pCommand = static_cast<sub_00000001409DAF70_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x28, 8));
    pCommand->nType = 0x27;
    pCommand->nSize = 0x28;
    pCommand->pTarget = pTarget;
    pCommand->nValueA = nValueA;
    pCommand->nValueB = nValueB;
    pCommand->pValue = pValue;
    pCommand->nValueC = nValueC;
}
