struct sub_00000001409EAAF0Strc
{
    char pad0[0x28];
    bool bActive;
    int nId;
    int nValue;
};

struct TT_CMap12Rec_FT;
void sub_00000001409EA7E0(TT_CMap12Rec_FT* cmap);   // 0x00000001409EA7E0
int sub_00000001409EA910(void* pArg, int* pValue, bool bFlag);   // 0x00000001409EA910
// iblis: differs the third argument is a bool (movzx r15d, r8b in the callee) and the caller returns its result

// 0x00000001409EAAF0
int sub_00000001409EAAF0(sub_00000001409EAAF0Strc* p, int* pId)
{
    if (p->bActive && p->nId == *pId)
    {
        sub_00000001409EA7E0((TT_CMap12Rec_FT*)p);
        if (p->bActive)
        {
            int nValue = p->nValue;
            *pId = p->nId;
            return nValue;
        }
        return 0;
    }
    return sub_00000001409EA910(p, pId, true);
}
