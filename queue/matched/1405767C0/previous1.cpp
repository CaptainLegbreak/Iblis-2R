// A vector's clear(): destroy each 0x88-byte element of [begin, end), then end = begin.
struct sub_00000001405767C0_Element { char pad[0x88]; };
struct sub_00000001405767C0_Vector { char pad[0x38]; sub_00000001405767C0_Element* pFirst; sub_00000001405767C0_Element* pLast; };

void sub_000000014057D540(sub_00000001405767C0_Element* pElement);   // 0x000000014057D540

// 0x00000001405767C0
void sub_00000001405767C0(sub_00000001405767C0_Vector* pVector)
{
    sub_00000001405767C0_Element* pLast = pVector->pLast;
    for (sub_00000001405767C0_Element* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_000000014057D540(p);
    }
    pVector->pLast = pVector->pFirst;
}
