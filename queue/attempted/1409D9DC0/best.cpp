struct Command_1409D9DC0
{
    int nType;
    int nSize;
    void* pTarget;
    unsigned char aData[16];
};

struct Source_1409D9DC0
{
    void* pUnknown00;
    void* pTarget;
    void* pUnknown10;
    unsigned char nFormat;
};

struct Value_1409D9DC0
{
    unsigned char aBytes[16];
};

struct Object_1409D9DC0
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

void* sub_00000001409C7D30(void* pBuffer, unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
void* sub_00000001409C3C10(unsigned char nFormat, const void* pSource, void* pDest);   // 0x00000001409C3C10

// 0x00000001409D9DC0
void sub_00000001409D9DC0(Object_1409D9DC0* pObject, Source_1409D9DC0* pSource, const Value_1409D9DC0* pValue)
{
    Command_1409D9DC0* pCommand = static_cast<Command_1409D9DC0*>(sub_00000001409C7D30(pObject->aBuffer, 0x20, 8));
    pCommand->nType = 9;
    pCommand->nSize = 0x20;
    pCommand->pTarget = pSource->pTarget;
    void* pDest = pCommand->aData;
    if (sub_00000001409C3C10(pSource->nFormat, pValue, pDest) != pDest)
        *reinterpret_cast<Value_1409D9DC0*>(pDest) = *pValue;
}
