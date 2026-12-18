void* sub_000000014068EDE0(void* pArg1);   // 0x000000014068EDE0
void sub_000000014081C860(void* pObject, void* pArg2);   // 0x000000014081C860

// 0x0000000140DE2B90
void sub_0000000140DE2B90(void* pArg1, void* pArg2)
{
    void* pResult = sub_000000014068EDE0(pArg1);
    sub_000000014081C860(pResult, pArg2);
}
