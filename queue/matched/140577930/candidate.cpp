void sub_00000001405973C0(void* pFirst, void* pLast);   // 0x00000001405973C0
struct sub_0000000140577930_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x0000000140577930
void sub_0000000140577930(sub_0000000140577930_Vector* pVector)
{
    sub_00000001405973C0(pVector->pFirst, pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
