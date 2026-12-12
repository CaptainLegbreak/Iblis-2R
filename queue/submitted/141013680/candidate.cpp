struct D2DataStrc
{
    char pad0x00[0xF8];
    float fScale;                           // 0xF8
};

struct D2HolderStrc
{
    D2DataStrc* pData;                      // 0x00
};

// The holder's scale, 1.0 when there is none.
// 0x0000000141013680
float sub_0000000141013680(const D2HolderStrc* pHolder)
{
    if (pHolder && pHolder->pData)
        return pHolder->pData->fScale;
    return 1.0f;
}
