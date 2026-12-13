// A vector's clear(): destroy each 0xD0-byte element of [begin, end), then end = begin.
struct sub_000000014057A290_Element { char pad[0xD0]; };
struct sub_000000014057A290_Vector { char pad[0x38]; sub_000000014057A290_Element* pFirst; sub_000000014057A290_Element* pLast; };

void sub_000000014057DF90(sub_000000014057A290_Element* pElement);   // 0x000000014057DF90

// 0x000000014057A290
void sub_000000014057A290(sub_000000014057A290_Vector* pVector)
{
    sub_000000014057A290_Element* pLast = pVector->pLast;
    for (sub_000000014057A290_Element* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_000000014057DF90(p);
    }
    pVector->pLast = pVector->pFirst;
}
