struct Sub_140D71DE0;
struct Meta_140D71DE0 { void* p00; void* p08; };
struct Message_140D71DE0
{
    void* pVtbl;                            // 0x00
    Meta_140D71DE0* pMeta;                  // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Sub_140D71DE0* pSub;                    // 0x18
};

extern Message_140D71DE0* g_0000000141DEB8C8; // 0x0000000141DEB8C8
int sub_000000014075AC60(Sub_140D71DE0* pValue); // 0x000000014075AC60
int sub_0000000140A6CFB0(Meta_140D71DE0** ppMeta); // 0x0000000140A6CFB0

// 0x0000000140D71DE0
int sub_0000000140D71DE0(Message_140D71DE0* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    if ((unsigned char)nBits && (nBits & 1))
    {
        Sub_140D71DE0* pSub = pThis->pSub;
        if (!pSub)
            pSub = g_0000000141DEB8C8->pSub;
        nSize = sub_000000014075AC60(pSub) + 1;
    }
    if (pThis->pMeta && pThis->pMeta->p08)
        nSize += sub_0000000140A6CFB0(&pThis->pMeta);
    pThis->nCachedSize = nSize;
    return nSize;
}
