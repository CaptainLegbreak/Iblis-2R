// A vector's clear(): destroy each 0x98-byte element of [begin, end), then end = begin.
struct PointerArray_14057E370 { char pad[0x98]; };
struct sub_0000000140578830_Vector { char pad[0x38]; PointerArray_14057E370* pFirst; PointerArray_14057E370* pLast; };

void sub_000000014057E370(PointerArray_14057E370* pArray);   // 0x000000014057E370

// 0x0000000140578830
void sub_0000000140578830(sub_0000000140578830_Vector* pVector)
{
    PointerArray_14057E370* pLast = pVector->pLast;
    for (PointerArray_14057E370* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_000000014057E370(p);
    }
    pVector->pLast = pVector->pFirst;
}
