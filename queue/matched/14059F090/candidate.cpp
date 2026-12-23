struct Record_1405B6F00;
void sub_00000001405B6F00(Record_1405B6F00* pBegin, Record_1405B6F00* pEnd);   // 0x00000001405B6F00
struct sub_000000014059F090_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x000000014059F090
void sub_000000014059F090(sub_000000014059F090_Vector* pVector)
{
    sub_00000001405B6F00((Record_1405B6F00*)pVector->pFirst, (Record_1405B6F00*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
