struct sub_0000000141038AC0Params { char pad0[8]; float fA; float fB; };
extern sub_0000000141038AC0Params g_0000000141EBB198;   // 0x0000000141EBB198

struct sub_0000000141038AC0Type { char pad0[0x70]; sub_0000000141038AC0Params* pParams; };
struct sub_0000000141038AC0Data
{
    char pad0[0x10];
    sub_0000000141038AC0Type* pType;
    char pad18[0x40 - 0x18];
    sub_0000000141038AC0Params* pOverride;
};
struct sub_0000000141038AC0Strc { char pad0[0x98]; sub_0000000141038AC0Data* pData; };

// 0x0000000141038AC0
float sub_0000000141038AC0(sub_0000000141038AC0Strc* p)
{
    sub_0000000141038AC0Data* pData = p->pData;
    sub_0000000141038AC0Params* pParams = pData->pOverride;
    if (!pParams)
    {
        sub_0000000141038AC0Params* pTypeParams = pData->pType->pParams;
        pParams = pTypeParams ? pTypeParams : &g_0000000141EBB198;
    }
    return pParams->fB;
}
