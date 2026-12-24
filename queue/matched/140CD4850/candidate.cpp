struct Obj_140CD4850 { char pad[0xD8]; void* pA; void* pB; void* pC; };

// 0x0000000140CD4850
bool sub_0000000140CD4850(Obj_140CD4850* pObj, void* pA, void* pB, void* pC)
{
    if (!pA || !pB || !pC)
        return false;
    pObj->pA = pA;
    pObj->pB = pB;
    pObj->pC = pC;
    return true;
}
