void sub_00000001410C53A0(void* pObject, void* pFirst, void* pSecond, int nFourth);   // 0x00000001410C53A0
struct sub_00000001410C5560_Object { char pad[0x10]; void* pTarget; char pad2[0x38]; int nKind; };

// 0x00000001410C5560
bool sub_00000001410C5560(sub_00000001410C5560_Object* pObject, void* pFirst, void* pSecond, void* pUnused, int nFourth)
{
    if (pObject->pTarget && pObject->nKind == 0x1C)
    {
        sub_00000001410C53A0(pObject, pFirst, pSecond, nFourth);
        return true;
    }
    return false;
}
