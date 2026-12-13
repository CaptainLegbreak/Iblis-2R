struct Object_0000000140E38030 { char pad0[0x1C0]; void* pBusy; char pad1C8[0x558 - 0x1C8]; void* pContext; void* pFirst; void* pSecond; };

// 0x0000000140E38030
int sub_0000000140E38030(Object_0000000140E38030* pObject, void* pFirst, void* pSecond, void* pContext)
{
    if (!pFirst || !pSecond)
    {
        return 8;
    }
    if (!pObject->pBusy)
    {
        pObject->pFirst = pFirst;
        pObject->pSecond = pSecond;
        pObject->pContext = pContext;
        return 0;
    }
    return 1;
}
