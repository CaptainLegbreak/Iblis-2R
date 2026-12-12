struct Object_140A156B0
{
    void** pVtbl;
};

typedef void* (*Fn_140A156B0)(Object_140A156B0* pObject, void* pFirst, int nFlag, void** pA, void** pB, void** pC, void** pD);

// 0x0000000140A156B0
void* sub_0000000140A156B0(Object_140A156B0* pObject, void* pFirst, void* pA, void* pB, void* pC, void* pD)
{
    return ((Fn_140A156B0)pObject->pVtbl[0x2A0 / 8])(pObject, pFirst, 1, &pA, &pB, &pC, &pD);
}
