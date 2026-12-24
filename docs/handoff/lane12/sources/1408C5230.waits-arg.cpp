struct Tag_00000001408C5230 {};
void sub_00000001408D0B30(void* pOwner, void* pFirst, void* pSecond, void* pThird, bool bFlag, Tag_00000001408C5230 tTag, void* pValue, int nValue);   // 0x00000001408D0B30

// 0x00000001408C5230
void sub_00000001408C5230(void* pFirst, void* pSecond, void* pThird, bool bFlag, Tag_00000001408C5230 tTag_p, void* pValue, int nValue)
{
    Tag_00000001408C5230 tTag = tTag_p;
    sub_00000001408D0B30(pFirst, pFirst, pSecond, pThird, bFlag, tTag, pValue, nValue);
}
