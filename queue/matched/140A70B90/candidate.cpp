struct Inner_140A70B90 { char pad[0x50]; int nStamp; };
struct Obj_140A70B90 { char pad[0x78]; Inner_140A70B90* pInner; int nStamp; char pad2[0xC]; int nValue; };

// 0x0000000140A70B90
int sub_0000000140A70B90(Obj_140A70B90* pObj, int* pStatus)
{
    if (*pStatus <= 0)
    {
        if (pObj->nStamp != pObj->pInner->nStamp)
            *pStatus = 0x19;
        else
            return pObj->nValue;
    }
    return 0;
}
