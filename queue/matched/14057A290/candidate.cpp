// A vector's clear(): destroy each 0xD0-byte element of [begin, end), then end = begin.
struct Element_14057DF90 { 
    ~Element_14057DF90();   // 0x000000014057DF90
char pad[0xD0]; };
struct sub_000000014057A290_Vector { char pad[0x38]; Element_14057DF90* pFirst; Element_14057DF90* pLast; };


// 0x000000014057A290
void sub_000000014057A290(sub_000000014057A290_Vector* pVector)
{
    Element_14057DF90* pLast = pVector->pLast;
    for (Element_14057DF90* p = pVector->pFirst; p != pLast; ++p)
    {
        p->~Element_14057DF90();
    }
    pVector->pLast = pVector->pFirst;
}
