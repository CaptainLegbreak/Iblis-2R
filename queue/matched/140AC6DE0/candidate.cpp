struct sub_0000000140AC6DE0_VTable
{
    void* pSlots[30];
    __int64 (*pfnCall)(void* pThis, void* pFirst, void* pSecond, __int64 nCount, void* pFourth);
};
struct sub_0000000140AC6DE0_Object { sub_0000000140AC6DE0_VTable* pVTable; };

// 0x0000000140AC6DE0
__int64 sub_0000000140AC6DE0(sub_0000000140AC6DE0_Object* pObject, void* pFirst, void* pSecond, void* pFourth)
{
    return pObject->pVTable->pfnCall(pObject, pFirst, pSecond, -1, pFourth);
}
