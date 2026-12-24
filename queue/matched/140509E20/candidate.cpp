// A vector's clear(): destroy each 0x98-byte element of [begin, end), then end = begin.
struct PointerArray_14050F960 { char pad[0x98]; };
struct sub_0000000140509E20_Vector { char pad[0x38]; PointerArray_14050F960* pFirst; PointerArray_14050F960* pLast; };

void sub_000000014050F960(PointerArray_14050F960* pArray);   // 0x000000014050F960

// 0x0000000140509E20
void sub_0000000140509E20(sub_0000000140509E20_Vector* pVector)
{
    PointerArray_14050F960* pLast = pVector->pLast;
    for (PointerArray_14050F960* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_000000014050F960(p);
    }
    pVector->pLast = pVector->pFirst;
}
