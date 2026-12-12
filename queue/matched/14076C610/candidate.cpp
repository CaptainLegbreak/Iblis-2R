struct Args_14076C610 { void* pA; void* pB; int nC; int nD; };
void sub_000000014076C410(void* pA, int nC, int nD, void* pB);   // 0x000000014076C410

// 0x000000014076C610
void sub_000000014076C610(Args_14076C610* pArgs)
{
    sub_000000014076C410(pArgs->pA, pArgs->nC, pArgs->nD, pArgs->pB);
}
