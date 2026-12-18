struct sub_00000001411EBC20_Owner
{
    char _unk0x00[0x3B6];
    bool bEnabled;                                   // +0x3B6
};

struct sub_00000001411EBC20_Self
{
    char _unk0x00[0x18];
    sub_00000001411EBC20_Owner* pOwner;              // +0x18
};

struct sub_00000001411EBC20_Request
{
    char _unk0x00[0x74];
    unsigned int dwFlags;                            // +0x74
};

int sub_00000001411EC640(sub_00000001411EBC20_Self* pSelf, sub_00000001411EBC20_Request* pRequest);   // 0x00000001411EC640

// 0x00000001411EBC20
int sub_00000001411EBC20(sub_00000001411EBC20_Self* pSelf, sub_00000001411EBC20_Request* pRequest)
{
    sub_00000001411EBC20_Owner* pOwner = pSelf->pOwner;
    pRequest->dwFlags &= ~2u;
    if (pOwner->bEnabled)
    {
        int nResult = sub_00000001411EC640(pSelf, pRequest);
        if (nResult)
        {
            return nResult;
        }
    }

    return 0;
}
