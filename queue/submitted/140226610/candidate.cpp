struct sub_0000000140226610_Info
{
    unsigned char pad0[0x9C];
    bool bEnabled;
};

struct sub_0000000140226610_Target
{
    unsigned char pad0[8];
    int nId;
    unsigned char padC[4];
    sub_0000000140226610_Info* pInfo;
};

struct sub_0000000140226610_Source
{
    unsigned char pad0[8];
    int nId;
};

struct sub_0000000140226610_Owner
{
    unsigned char pad0[0x610];
    sub_0000000140226610_Target* pTarget;
};

sub_0000000140226610_Source* sub_00000001402264B0(sub_0000000140226610_Owner* pOwner); // 0x00000001402264B0
void sub_0000000140149590(char nType, int nMode, int nTargetId, int nSourceId, int nArg5, int nArg6, int nArg7); // 0x0000000140149590

// 0x0000000140226610
void sub_0000000140226610(sub_0000000140226610_Owner* pOwner)
{
    sub_0000000140226610_Target* pTarget = pOwner->pTarget;
    sub_0000000140226610_Source* pSource = sub_00000001402264B0(pOwner);
    if (pTarget && pTarget->pInfo->bEnabled)
    {
        int nSourceId = -1;
        if (pSource)
            nSourceId = pSource->nId;
        sub_0000000140149590(0x63, 1, pTarget->nId, nSourceId, 0, 0, 0);
    }
}
