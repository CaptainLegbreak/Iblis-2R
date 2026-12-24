struct Rec_140DBE190 { char pad[0x10]; int nValue; };
struct Arg_140DBE190 { char pad[0x10]; Rec_140DBE190* pRec; };

// 0x0000000140DBE190
int sub_0000000140DBE190(void* pThis, Arg_140DBE190* pArg)
{
    if (pArg->pRec)
        pArg->pRec->nValue = 0;
    return 0;
}
