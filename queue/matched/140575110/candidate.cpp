// A vector's clear(): destroy each 0xD0-byte element of [begin, end), then end = begin.
struct sub_0000000140575110_Element { char pad[0xD0]; };
struct sub_0000000140575110_Vector { char pad[0x38]; sub_0000000140575110_Element* pFirst; sub_0000000140575110_Element* pLast; };

void sub_000000014057CEA0(sub_0000000140575110_Element* pElement);   // 0x000000014057CEA0

// 0x0000000140575110
void sub_0000000140575110(sub_0000000140575110_Vector* pVector)
{
    sub_0000000140575110_Element* pLast = pVector->pLast;
    for (sub_0000000140575110_Element* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_000000014057CEA0(p);
    }
    pVector->pLast = pVector->pFirst;
}
