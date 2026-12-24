struct Tag_0000000140936AA0 {};
void sub_0000000140942460(void* pOwner, void* pFirst, void* pSecond, void* pThird, bool bFlag, Tag_0000000140936AA0 tTag, void* pValue, int nValue);   // 0x0000000140942460

// 0x0000000140936AA0
void sub_0000000140936AA0(void* pFirst, void* pSecond, void* pThird, bool bFlag, Tag_0000000140936AA0 tTag_p, void* pValue, int nValue)
{
    Tag_0000000140936AA0 tTag = tTag_p;
    sub_0000000140942460(pFirst, pFirst, pSecond, pThird, bFlag, tTag, pValue, nValue);
}
