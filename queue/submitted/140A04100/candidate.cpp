struct Info_140A04100
{
    char unk0x00[0x08];
    unsigned int nFlags;                    // 0x08
    char unk0x0C[0x04];
    unsigned int nCount;                    // 0x10
};

struct Context_140A04100
{
    char unk0x00[0x08];
    Info_140A04100* pInfo;                  // 0x08
};


int sub_0000000140A06BB0(char* pRequest, Context_140A04100* pContext, unsigned int nIndex, unsigned int nFlags);   // 0x0000000140A06BB0

// Checks the arguments, settles the request flags against the info's flags and picks the request's buffer, then
// hands on to 0x140A06BB0.
// 0x0000000140A04100
int sub_0000000140A04100(Context_140A04100* pContext, char* pRequest, unsigned int nIndex, unsigned int nFlags)
{
    Info_140A04100* pInfo = pContext->pInfo;
    if (!pRequest)
    {
        return 36;
    }
    if (!pInfo)
    {
        return 35;
    }
    if (nIndex >= pInfo->nCount)
    {
        return 6;
    }

    if (nFlags & 2)
    {
        if (pInfo->nFlags & 0x2000)
        {
            nFlags &= ~2u;
        }
        if (nFlags & 0x8000)
        {
            nFlags |= 2;
        }
    }
    if (nFlags & 0x401)
    {
        nFlags |= 9;
        if (!(pInfo->nFlags & 0x2000))
        {
            nFlags |= 2;
        }
    }

    *(char**)(pRequest + 0x40) = pRequest + (!(nFlags & 2) ? 0x48 : 0x18);
    return sub_0000000140A06BB0(pRequest, pContext, nIndex, nFlags);
}
