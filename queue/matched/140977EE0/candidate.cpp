struct sub_0000000140977EE0Strc
{
    char pad0[0x28];
    bool bActive;
    int nId;
    int nValue;
};

struct TT_CMap12Rec_FT;
void sub_0000000140977BD0(TT_CMap12Rec_FT* cmap);   // 0x0000000140977BD0
int sub_0000000140977D00(void* pArg, int* pValue, bool bFlag);   // 0x0000000140977D00
// iblis: differs the third argument is a bool (movzx r15d, r8b in the callee) and the caller returns its result

// 0x0000000140977EE0
int sub_0000000140977EE0(sub_0000000140977EE0Strc* p, int* pId)
{
    if (p->bActive && p->nId == *pId)
    {
        sub_0000000140977BD0((TT_CMap12Rec_FT*)p);
        if (p->bActive)
        {
            int nValue = p->nValue;
            *pId = p->nId;
            return nValue;
        }
        return 0;
    }
    return sub_0000000140977D00(p, pId, true);
}
