struct Object_140A15730
{
    void** pVtbl;
};

typedef void* (*Fn_140A15730)(Object_140A15730* pObject, void* pFirst, int nFlag, void** pA, void** pB, void** pC, void** pD);

// 0x0000000140A15730
void* sub_0000000140A15730(Object_140A15730* pObject, void* pFirst, void* pA, void* pB, void* pC, void* pD)
{
    return ((Fn_140A15730)pObject->pVtbl[0xE8 / 8])(pObject, pFirst, 1, &pA, &pB, &pC, &pD);
}
