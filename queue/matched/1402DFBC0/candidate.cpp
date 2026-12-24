// Forwards to sub_00000001402DFA80, passing the second argument twice.
void sub_00000001402DFA80(void* pObject, void* pFirst, void* pSecond, void* pThird);   // 0x00000001402DFA80

// 0x00000001402DFBC0
void sub_00000001402DFBC0(void* pObject, void* pValue, void* pOther)
{
    return sub_00000001402DFA80(pObject, pValue, pValue, pOther);
}
