// A vector's clear(): destroy each 0x290-byte element of [begin, end), then end = begin.
struct Owner_14050F2E0 { 
    ~Owner_14050F2E0();   // 0x000000014050F2E0
char pad[0x290]; };
struct sub_00000001405099D0_Vector { char pad[0x38]; Owner_14050F2E0* pFirst; Owner_14050F2E0* pLast; };


// 0x00000001405099D0
void sub_00000001405099D0(sub_00000001405099D0_Vector* pVector)
{
    Owner_14050F2E0* pLast = pVector->pLast;
    for (Owner_14050F2E0* p = pVector->pFirst; p != pLast; ++p)
    {
        p->~Owner_14050F2E0();
    }
    pVector->pLast = pVector->pFirst;
}
