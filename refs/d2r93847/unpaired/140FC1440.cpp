// Stores in *ppResult what 0x140FC1480 returns for the id and the owner's value at +0x08; returns ppResult.

struct sub_0000000140FC1440_Owner
{
    void* pUnknown;                                  // +0x00
    int nValue;                                      // +0x08
};

void* sub_0000000140FC1480(int nId, int nValue);   // 0x0000000140FC1480

// 0x0000000140FC1440
void** sub_0000000140FC1440(sub_0000000140FC1440_Owner* pOwner, void** ppResult, int nId)
{
    *ppResult = sub_0000000140FC1480(nId, pOwner->nValue);
    return ppResult;
}
