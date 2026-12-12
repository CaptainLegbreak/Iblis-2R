void sub_0000000140597430(void* pFirst, void* pLast);   // 0x0000000140597430
struct sub_0000000140578120_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x0000000140578120
void sub_0000000140578120(sub_0000000140578120_Vector* pVector)
{
    sub_0000000140597430(pVector->pFirst, pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
