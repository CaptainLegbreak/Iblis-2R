struct Obj_140D58AB0 { char pad[0xD8]; void* pA; void* pB; void* pC; };

// 0x0000000140D58AB0
bool sub_0000000140D58AB0(Obj_140D58AB0* pObj, void* pA, void* pB, void* pC)
{
    if (!pA || !pB || !pC)
        return false;
    pObj->pA = pA;
    pObj->pB = pB;
    pObj->pC = pC;
    return true;
}
