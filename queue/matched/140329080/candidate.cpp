// Forwards to sub_0000000140328F50, passing the second argument twice.
void sub_0000000140328F50(void* pObject, void* pFirst, void* pSecond, void* pThird);   // 0x0000000140328F50

// 0x0000000140329080
void sub_0000000140329080(void* pObject, void* pValue, void* pOther)
{
    return sub_0000000140328F50(pObject, pValue, pValue, pOther);
}
