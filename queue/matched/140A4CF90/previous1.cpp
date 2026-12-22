struct sub_0000000140A4CF90_Command
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned int nValue;
};

struct sub_0000000140A4CF90_Target
{
    unsigned char aUnknown00[4];
    unsigned char bState;
};

struct sub_0000000140A4CF90_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

void* sub_0000000140A3AA20(void* pBuffer, unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20

// 0x0000000140A4CF90
void sub_0000000140A4CF90(sub_0000000140A4CF90_Object* pObject, sub_0000000140A4CF90_Target* pTarget, unsigned int nValue)
{
    if (pTarget->bState == 1)
    {
        sub_0000000140A4CF90_Command* pCommand = static_cast<sub_0000000140A4CF90_Command*>(sub_0000000140A3AA20(pObject->aBuffer, 0x18, 8));
        pCommand->nType = 0x38;
        pCommand->nSize = 0x18;
        pCommand->pTarget = pTarget;
        pCommand->nValue = nValue;
    }
}
