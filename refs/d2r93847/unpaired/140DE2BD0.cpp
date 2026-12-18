void* sub_00000001406DAA90(void* pArg1);   // 0x00000001406DAA90
void sub_000000014081C860(void* pObject, void* pArg2);   // 0x000000014081C860

// 0x0000000140DE2BD0
void sub_0000000140DE2BD0(void* pArg1, void* pArg2)
{
    void* pResult = sub_00000001406DAA90(pArg1);
    sub_000000014081C860(pResult, pArg2);
}
