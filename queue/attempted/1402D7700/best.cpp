// True when the thing's data value at +0x18 equals its remaining amount (base minus the amount in 40ths, rounded up).
struct sub_00000001402D7780_Data
{
    unsigned char aUnknown00[0x10];
    short nBase;
    unsigned char aUnknown12[2];
    float fAmount;
    int nValue;   // 0x18
};

struct sub_00000001402D7780_Thing
{
    int nType;
    unsigned char aUnknown04[0xC];
    sub_00000001402D7780_Data* pData;
};

extern "C" float __cdecl ceilf(float fValue);   // 0x00000001415A72F8

inline int GetRemaining_1402D7700(const sub_00000001402D7780_Thing* pThing)
{
    if (pThing != nullptr && pThing->nType == 3 && pThing->pData != nullptr)
    {
        const sub_00000001402D7780_Data* pData = pThing->pData;
        return pData->nBase - static_cast<int>(ceilf(pData->fAmount / 40.0f));
    }
    return 0;
}

inline sub_00000001402D7780_Data* GetData_1402D7700(const sub_00000001402D7780_Thing* pThing)
{
    if (pThing != nullptr && pThing->nType == 3)
    {
        return pThing->pData;
    }
    return nullptr;
}

// 0x00000001402D7700
int sub_00000001402D7700(const sub_00000001402D7780_Thing* pThing)
{
    sub_00000001402D7780_Data* pData = GetData_1402D7700(pThing);
    int nRemaining = GetRemaining_1402D7700(pThing);
    return pData && pData->nValue == nRemaining;
}
