struct sub_00000001402D7780_Data
{
    unsigned char aUnknown00[0x10];
    short nBase;
    unsigned char aUnknown12[2];
    float fAmount;
};

struct sub_00000001402D7780_Thing
{
    int nType;
    unsigned char aUnknown04[0xC];
    sub_00000001402D7780_Data* pData;
};

extern "C" float __cdecl ceilf(float fValue);   // 0x00000001415A72F8

// 0x00000001402D7780
int sub_00000001402D7780(const sub_00000001402D7780_Thing* pThing)
{
    if (pThing != nullptr && pThing->nType == 3 && pThing->pData != nullptr)
    {
        const sub_00000001402D7780_Data* pData = pThing->pData;
        return pData->nBase - static_cast<int>(ceilf(pData->fAmount / 40.0f));
    }
    return 0;
}
