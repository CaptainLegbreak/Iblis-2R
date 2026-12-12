float sub_00000001415A72F8(float fValue);   // 0x00000001415A72F8

struct Data_1402D76C0
{
    char pad0[0x14];
    float fValue;   // 0x14
};

struct Entry_1402D76C0
{
    int nType;                 // 0x00
    char pad4[0x10 - 4];
    Data_1402D76C0* pData;     // 0x10
};

// 0x00000001402D76C0
int sub_00000001402D76C0(Entry_1402D76C0* pEntry)
{
    if (pEntry && pEntry->nType == 3 && pEntry->pData)
        return (int)sub_00000001415A72F8(pEntry->pData->fValue / 40.0f);
    return 0;
}
