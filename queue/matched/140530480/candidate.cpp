struct Record_1405483D0;
void sub_00000001405483D0(Record_1405483D0* pBegin, Record_1405483D0* pEnd);   // 0x00000001405483D0
struct sub_0000000140530480_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x0000000140530480
void sub_0000000140530480(sub_0000000140530480_Vector* pVector)
{
    sub_00000001405483D0((Record_1405483D0*)pVector->pFirst, (Record_1405483D0*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
