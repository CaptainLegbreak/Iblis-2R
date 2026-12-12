void sub_00000001405974B0(void* pFirst, void* pLast);   // 0x00000001405974B0
struct sub_0000000140578570_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x0000000140578570
void sub_0000000140578570(sub_0000000140578570_Vector* pVector)
{
    sub_00000001405974B0(pVector->pFirst, pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
