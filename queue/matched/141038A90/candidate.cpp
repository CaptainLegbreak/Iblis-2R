struct sub_0000000141038A90Params { char pad0[8]; float fA; float fB; };
extern sub_0000000141038A90Params g_0000000141EBB198;   // 0x0000000141EBB198

struct sub_0000000141038A90Type { char pad0[0x70]; sub_0000000141038A90Params* pParams; };
struct sub_0000000141038A90Data
{
    char pad0[0x10];
    sub_0000000141038A90Type* pType;
    char pad18[0x40 - 0x18];
    sub_0000000141038A90Params* pOverride;
};
struct sub_0000000141038A90Strc { char pad0[0x98]; sub_0000000141038A90Data* pData; };

// 0x0000000141038A90
float sub_0000000141038A90(sub_0000000141038A90Strc* p)
{
    sub_0000000141038A90Data* pData = p->pData;
    sub_0000000141038A90Params* pParams = pData->pOverride;
    if (!pParams)
    {
        sub_0000000141038A90Params* pTypeParams = pData->pType->pParams;
        pParams = pTypeParams ? pTypeParams : &g_0000000141EBB198;
    }
    return pParams->fA;
}
