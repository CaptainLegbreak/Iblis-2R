struct Record_140528A90;
void sub_0000000140528A90(Record_140528A90* pFirst, Record_140528A90* pLast);   // 0x0000000140528A90
struct sub_0000000140508F20_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x0000000140508F20
void sub_0000000140508F20(sub_0000000140508F20_Vector* pVector)
{
    sub_0000000140528A90((Record_140528A90*)pVector->pFirst, (Record_140528A90*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
