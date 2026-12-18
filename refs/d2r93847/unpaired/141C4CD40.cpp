struct sub_0000000141C4CD40_Value
{
    char _unk0x00[0x8];
    int nCount;                                      // +0x08
};

int sub_0000000141C4CB60(sub_0000000141C4CD40_Value* pSource, sub_0000000141C4CD40_Value* pTarget);   // 0x0000000141C4CB60

// 0x0000000141C4CD40
int sub_0000000141C4CD40(sub_0000000141C4CD40_Value* pSource, sub_0000000141C4CD40_Value* pTarget)
{
    if (pSource != pTarget)
    {
        int nResult = sub_0000000141C4CB60(pSource, pTarget);
        if (nResult)
        {
            return nResult;
        }
    }

    pTarget->nCount = 0;
    return 0;
}
