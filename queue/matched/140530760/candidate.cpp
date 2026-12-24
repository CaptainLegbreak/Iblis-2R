struct Record_140548430;
void sub_0000000140548430(Record_140548430* pBegin, Record_140548430* pEnd);   // 0x0000000140548430
struct sub_0000000140530760_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x0000000140530760
void sub_0000000140530760(sub_0000000140530760_Vector* pVector)
{
    sub_0000000140548430((Record_140548430*)pVector->pFirst, (Record_140548430*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
