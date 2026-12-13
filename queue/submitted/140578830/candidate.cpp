// A vector's clear(): destroy each 0x98-byte element of [begin, end), then end = begin.
struct sub_0000000140578830_Element { char pad[0x98]; };
struct sub_0000000140578830_Vector { char pad[0x38]; sub_0000000140578830_Element* pFirst; sub_0000000140578830_Element* pLast; };

void sub_000000014057E370(sub_0000000140578830_Element* pElement);   // 0x000000014057E370

// 0x0000000140578830
void sub_0000000140578830(sub_0000000140578830_Vector* pVector)
{
    sub_0000000140578830_Element* pLast = pVector->pLast;
    for (sub_0000000140578830_Element* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_000000014057E370(p);
    }
    pVector->pLast = pVector->pFirst;
}
