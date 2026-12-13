struct sub_00000001409EAFE0Strc
{
    char pad0[0x28];
    bool bActive;
    int nId;
    int nValue;
};

void sub_00000001409EAD10(sub_00000001409EAFE0Strc* p);   // 0x00000001409EAD10
int sub_00000001409EAE10(void* pArg, int* pValue, bool bFlag);   // 0x00000001409EAE10
// iblis: differs the third argument is a bool (movzx r15d, r8b in the callee) and the caller returns its result

// 0x00000001409EAFE0
int sub_00000001409EAFE0(sub_00000001409EAFE0Strc* p, int* pId)
{
    if (p->bActive && p->nId == *pId)
    {
        sub_00000001409EAD10(p);
        if (p->bActive)
        {
            int nValue = p->nValue;
            *pId = p->nId;
            return nValue;
        }
        return 0;
    }
    return sub_00000001409EAE10(p, pId, true);
}
