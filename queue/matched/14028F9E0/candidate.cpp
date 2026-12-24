float ceilf(float fValue);   // 0x0000000141518C38

struct Data_14028F9E0
{
    char pad0[0x14];
    float fValue;   // 0x14
};

struct Entry_14028F9E0
{
    int nType;                 // 0x00
    char pad4[0x10 - 4];
    Data_14028F9E0* pData;     // 0x10
};

// 0x000000014028F9E0
int sub_000000014028F9E0(Entry_14028F9E0* pEntry)
{
    if (pEntry && pEntry->nType == 3 && pEntry->pData)
        return (int)ceilf(pEntry->pData->fValue / 40.0f);
    return 0;
}
