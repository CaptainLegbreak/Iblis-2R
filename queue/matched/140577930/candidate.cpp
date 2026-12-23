struct Record_1405973C0;
void sub_00000001405973C0(Record_1405973C0* pFirst, Record_1405973C0* pLast);   // 0x00000001405973C0
struct sub_0000000140577930_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x0000000140577930
void sub_0000000140577930(sub_0000000140577930_Vector* pVector)
{
    sub_00000001405973C0((Record_1405973C0*)pVector->pFirst, (Record_1405973C0*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
