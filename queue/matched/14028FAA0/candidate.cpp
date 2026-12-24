struct sub_000000014028FAA0_Data
{
    unsigned char aUnknown00[0x10];
    short nBase;
    unsigned char aUnknown12[2];
    float fAmount;
};

struct sub_000000014028FAA0_Thing
{
    int nType;
    unsigned char aUnknown04[0xC];
    sub_000000014028FAA0_Data* pData;
};

extern "C" float __cdecl ceilf(float fValue);   // 0x0000000141518C38

// 0x000000014028FAA0
int sub_000000014028FAA0(const sub_000000014028FAA0_Thing* pThing)
{
    if (pThing != nullptr && pThing->nType == 3 && pThing->pData != nullptr)
    {
        const sub_000000014028FAA0_Data* pData = pThing->pData;
        return pData->nBase - static_cast<int>(ceilf(pData->fAmount / 40.0f));
    }
    return 0;
}
