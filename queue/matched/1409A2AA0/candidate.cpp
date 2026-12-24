struct Object_1409A2AA0
{
    void** pVtbl;
};

typedef void* (*Fn_1409A2AA0)(Object_1409A2AA0* pObject, void* pFirst, int nFlag, void** pA, void** pB, void** pC, void** pD);

// 0x00000001409A2AA0
void* sub_00000001409A2AA0(Object_1409A2AA0* pObject, void* pFirst, void* pA, void* pB, void* pC, void* pD)
{
    return ((Fn_1409A2AA0)pObject->pVtbl[0x2A0 / 8])(pObject, pFirst, 1, &pA, &pB, &pC, &pD);
}
