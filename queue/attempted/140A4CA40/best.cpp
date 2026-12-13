struct Command_140A4CA40
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned char aData[16];
};

struct Source_140A4CA40
{
    void* pUnknown00;
    void* pTarget;
    void* pUnknown10;
    unsigned char nFormat;
};

struct Value_140A4CA40
{
    unsigned char aBytes[16];
};

struct Object_140A4CA40
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

void* sub_0000000140A3AA20(void* pBuffer, unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
void* sub_0000000140A36970(unsigned char nFormat, const void* pSource, void* pDest);   // 0x0000000140A36970

// 0x0000000140A4CA40
void sub_0000000140A4CA40(Object_140A4CA40* pObject, Source_140A4CA40* pSource, const Value_140A4CA40* pValue)
{
    Command_140A4CA40* pCommand = static_cast<Command_140A4CA40*>(sub_0000000140A3AA20(pObject->aBuffer, 0x20, 8));
    pCommand->nType = 10;
    pCommand->nSize = 0x20;
    pCommand->pTarget = pSource->pTarget;
    void* pDest = pCommand->aData;
    if (sub_0000000140A36970(pSource->nFormat, pValue, pDest) != pDest)
        *reinterpret_cast<Value_140A4CA40*>(pDest) = *pValue;
}
