// Copies an optional 0x404-byte block: the has-value flag at 0x404 always, the block only when the flag is set.
struct Block_1406096B0
{
    unsigned char aData[0x404];
};

struct Optional_1406096B0
{
    Block_1406096B0 tValue;                 // 0x000
    bool bHasValue;                         // 0x404
};

// 0x00000001406096B0
Optional_1406096B0* sub_00000001406096B0(Optional_1406096B0* pThis, const Optional_1406096B0* pOther)
{
    pThis->bHasValue = pOther->bHasValue;
    if (pThis->bHasValue)
        pThis->tValue = pOther->tValue;
    return pThis;
}
