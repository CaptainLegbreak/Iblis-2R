// True when the thing's data value at +0x18 equals its remaining amount (base minus the amount in 40ths, rounded up).
struct sub_000000014028FAA0_Data
{
    unsigned char aUnknown00[0x10];
    short nBase;
    unsigned char aUnknown12[2];
    float fAmount;
    int nValue;   // 0x18
};

struct sub_000000014028FAA0_Thing
{
    int nType;
    unsigned char aUnknown04[0xC];
    sub_000000014028FAA0_Data* pData;
};

extern "C" float __cdecl ceilf(float fValue);   // 0x0000000141518C38

inline int GetRemaining_14028FA20(const sub_000000014028FAA0_Thing* pThing)
{
    if (pThing != nullptr && pThing->nType == 3 && pThing->pData != nullptr)
    {
        const sub_000000014028FAA0_Data* pData = pThing->pData;
        return pData->nBase - static_cast<int>(ceilf(pData->fAmount / 40.0f));
    }
    return 0;
}

inline sub_000000014028FAA0_Data* GetData_14028FA20(const sub_000000014028FAA0_Thing* pThing)
{
    if (pThing != nullptr && pThing->nType == 3)
    {
        return pThing->pData;
    }
    return nullptr;
}

// 0x000000014028FA20
int sub_000000014028FA20(const sub_000000014028FAA0_Thing* pThing)
{
    sub_000000014028FAA0_Data* pData = GetData_14028FA20(pThing);
    int nRemaining = GetRemaining_14028FA20(pThing);
    return pData && pData->nValue == nRemaining;
}
