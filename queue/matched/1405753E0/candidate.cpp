// A vector's clear(): destroy each 0x250-byte element of [begin, end), then end = begin.
struct sub_00000001405753E0_Element { char pad[0x250]; };
struct sub_00000001405753E0_Vector { char pad[0x38]; sub_00000001405753E0_Element* pFirst; sub_00000001405753E0_Element* pLast; };

void sub_000000014057D210(sub_00000001405753E0_Element* pElement);   // 0x000000014057D210

// 0x00000001405753E0
void sub_00000001405753E0(sub_00000001405753E0_Vector* pVector)
{
    sub_00000001405753E0_Element* pLast = pVector->pLast;
    for (sub_00000001405753E0_Element* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_000000014057D210(p);
    }
    pVector->pLast = pVector->pFirst;
}
