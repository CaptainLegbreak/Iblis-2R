void sub_00000001410410D0(void* pObject, void* pFirst, void* pSecond, int nFourth);   // 0x00000001410410D0
struct sub_0000000141041290_Object { char pad[0x10]; void* pTarget; char pad2[0x38]; int nKind; };

// 0x0000000141041290
bool sub_0000000141041290(sub_0000000141041290_Object* pObject, void* pFirst, void* pSecond, void* pUnused, int nFourth)
{
    if (pObject->pTarget && pObject->nKind == 0x1C)
    {
        sub_00000001410410D0(pObject, pFirst, pSecond, nFourth);
        return true;
    }
    return false;
}
