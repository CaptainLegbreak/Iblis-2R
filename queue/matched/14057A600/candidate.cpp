void sub_0000000140548190(void* pFirst, void* pLast);   // 0x0000000140548190
struct sub_000000014057A600_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x000000014057A600
void sub_000000014057A600(sub_000000014057A600_Vector* pVector)
{
    sub_0000000140548190(pVector->pFirst, pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
