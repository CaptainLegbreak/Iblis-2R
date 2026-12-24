struct sub_00000001409783D0Strc
{
    char pad0[0x28];
    bool bActive;
    int nId;
    int nValue;
};

void sub_0000000140978100(sub_00000001409783D0Strc* p);   // 0x0000000140978100
int sub_0000000140978200(void* pArg, int* pValue, bool bFlag);   // 0x0000000140978200
// iblis: differs the third argument is a bool (movzx r15d, r8b in the callee) and the caller returns its result

// 0x00000001409783D0
int sub_00000001409783D0(sub_00000001409783D0Strc* p, int* pId)
{
    if (p->bActive && p->nId == *pId)
    {
        sub_0000000140978100(p);
        if (p->bActive)
        {
            int nValue = p->nValue;
            *pId = p->nId;
            return nValue;
        }
        return 0;
    }
    return sub_0000000140978200(p, pId, true);
}
