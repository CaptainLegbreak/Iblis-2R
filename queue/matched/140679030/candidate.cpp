// Copies an optional 0x404-byte block: the has-value flag at 0x404 always, the block only when the flag is set.
struct Block_140679030
{
    unsigned char aData[0x404];
};

struct Optional_140679030
{
    Block_140679030 tValue;                 // 0x000
    bool bHasValue;                         // 0x404
};

// 0x0000000140679030
Optional_140679030* sub_0000000140679030(Optional_140679030* pThis, const Optional_140679030* pOther)
{
    pThis->bHasValue = pOther->bHasValue;
    if (pThis->bHasValue)
        pThis->tValue = pOther->tValue;
    return pThis;
}
