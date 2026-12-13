struct Inner_140AEA920 { char pad[0x50]; int nStamp; };
struct Obj_140AEA920 { char pad[0x78]; Inner_140AEA920* pInner; int nStamp; char pad2[0xC]; int nValue; };

// 0x0000000140AEA920
int sub_0000000140AEA920(Obj_140AEA920* pObj, int* pStatus)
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
