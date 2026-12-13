struct Value_140805540
{
    float fValue;
};

void sub_0000000140805540(void* pData, Value_140805540 tValue, int nSize);   // 0x0000000140805540
// iblis: differs the value travels as a 4-byte struct, so it is passed in edx

struct Settings_140FCA2D0
{
    char pad0[0x10];
    int nMode;        // 0x10
    char pad14[0x64 - 0x14];
    float fNear;      // 0x64
    float fFar;       // 0x68
};

struct Request_140FCA2D0
{
    void* pData;      // 0x00
    int nSize;        // 0x08
    int nType;        // 0x0C
};

struct Source_140FCA2D0
{
    char pad0[0x18];
    Settings_140FCA2D0* pSettings;   // 0x18
};

// Fills a type-4 request with the distance for the current mode: the near value for modes 1 and 2, the far value
// for 3 and 4. Returns whether it answered.
// 0x0000000140FCA2D0
bool sub_0000000140FCA2D0(Source_140FCA2D0* pSource, Request_140FCA2D0* pRequest)
{
    Settings_140FCA2D0* pSettings = pSource->pSettings;
    if (!pSettings || !pRequest->pData || !pRequest->nSize || pRequest->nType != 4)
        return false;
    float fValue;
    switch (pSettings->nMode)
    {
    case 1:
    case 2:
        fValue = pSettings->fNear;
        break;
    case 3:
    case 4:
        fValue = pSettings->fFar;
        break;
    default:
        return false;
    }
    Value_140805540 tValue = { fValue };
    sub_0000000140805540(pRequest->pData, tValue, pRequest->nSize);
    return true;
}
