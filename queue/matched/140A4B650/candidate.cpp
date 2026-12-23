struct sub_0000000140A4B650_Vector
{
    float fX;
    float fY;
    float fZ;
};

struct sub_0000000140A4B650_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
    sub_0000000140A4B650_Vector vector;
};

struct sub_0000000140A4B650_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4B650
void sub_0000000140A4B650(sub_0000000140A4B650_Object* pObject, void* pTarget, void* pValue, const sub_0000000140A4B650_Vector* pVector)
{
    sub_0000000140A4B650_Command* pCommand = static_cast<sub_0000000140A4B650_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x28, 8));
    pCommand->nType = 1;
    pCommand->nSize = 0x28;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
    pCommand->vector = *pVector;
}
