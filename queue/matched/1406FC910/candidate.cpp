struct Args_1406FC910 { void* pA; void* pB; int nC; int nD; };
void sub_00000001406FC710(void* pA, int nC, int nD, void* pB);   // 0x00000001406FC710

// 0x00000001406FC910
void sub_00000001406FC910(Args_1406FC910* pArgs)
{
    sub_00000001406FC710(pArgs->pA, pArgs->nC, pArgs->nD, pArgs->pB);
}
