struct sub_0000000141132400_Self
{
    char _unk0x00[0x148];
    void* pContext;                                  // +0x148
};

void* sub_0000000141115FF0(void* pTarget, void* pContext, void* pArg, bool bFlag, void* pValue);   // 0x0000000141115FF0

// 0x0000000141132400
void* sub_0000000141132400(sub_0000000141132400_Self* pSelf, void* pTarget, void* pValue)
{
    return sub_0000000141115FF0(pTarget, pSelf->pContext, nullptr, true, pValue);
}
