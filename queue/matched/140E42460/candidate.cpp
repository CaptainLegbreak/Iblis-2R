struct Rec_140E42460 { char pad[0x10]; int nValue; };
struct Arg_140E42460 { char pad[0x10]; Rec_140E42460* pRec; };

// 0x0000000140E42460
int sub_0000000140E42460(void* pThis, Arg_140E42460* pArg)
{
    if (pArg->pRec)
        pArg->pRec->nValue = 0;
    return 0;
}
