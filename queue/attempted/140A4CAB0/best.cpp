struct Command_140A4CAB0
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned char aData[16];
};

struct Source_140A4CAB0
{
    void* pUnknown00;
    void* pTarget;
    void* pUnknown10;
    unsigned char nFormat;
};

struct Value_140A4CAB0
{
    unsigned char aBytes[16];
};

struct Object_140A4CAB0
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

void* sub_0000000140A3AA20(void* pBuffer, unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
void* sub_0000000140A36900(unsigned char nFormat, const void* pSource, void* pDest);   // 0x0000000140A36900

// 0x0000000140A4CAB0
void sub_0000000140A4CAB0(Object_140A4CAB0* pObject, Source_140A4CAB0* pSource, const Value_140A4CAB0* pValue)
{
    Command_140A4CAB0* pCommand = static_cast<Command_140A4CAB0*>(sub_0000000140A3AA20(pObject->aBuffer, 0x20, 8));
    pCommand->nType = 9;
    pCommand->nSize = 0x20;
    pCommand->pTarget = pSource->pTarget;
    void* pDest = pCommand->aData;
    if (sub_0000000140A36900(pSource->nFormat, pValue, pDest) != pDest)
        *reinterpret_cast<Value_140A4CAB0*>(pDest) = *pValue;
}
