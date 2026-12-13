// A vector's clear(): destroy each 0x290-byte element of [begin, end), then end = begin.
struct sub_00000001405783E0_Element { char pad[0x290]; };
struct sub_00000001405783E0_Vector { char pad[0x38]; sub_00000001405783E0_Element* pFirst; sub_00000001405783E0_Element* pLast; };

void sub_000000014057DCF0(sub_00000001405783E0_Element* pElement);   // 0x000000014057DCF0

// 0x00000001405783E0
void sub_00000001405783E0(sub_00000001405783E0_Vector* pVector)
{
    sub_00000001405783E0_Element* pLast = pVector->pLast;
    for (sub_00000001405783E0_Element* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_000000014057DCF0(p);
    }
    pVector->pLast = pVector->pFirst;
}
