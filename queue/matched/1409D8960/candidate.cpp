struct sub_00000001409D8960_Vector
{
    float fX;
    float fY;
    float fZ;
};

struct sub_00000001409D8960_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
    sub_00000001409D8960_Vector vector;
};

struct sub_00000001409D8960_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D8960
void sub_00000001409D8960(sub_00000001409D8960_Object* pObject, void* pTarget, void* pValue, const sub_00000001409D8960_Vector* pVector)
{
    sub_00000001409D8960_Command* pCommand = static_cast<sub_00000001409D8960_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x28, 8));
    pCommand->nType = 1;
    pCommand->nSize = 0x28;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
    pCommand->vector = *pVector;
}
