struct Record_1405B6EA0;
void sub_00000001405B6EA0(Record_1405B6EA0* pBegin, Record_1405B6EA0* pEnd);   // 0x00000001405B6EA0
struct sub_000000014059EDB0_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x000000014059EDB0
void sub_000000014059EDB0(sub_000000014059EDB0_Vector* pVector)
{
    sub_00000001405B6EA0((Record_1405B6EA0*)pVector->pFirst, (Record_1405B6EA0*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
