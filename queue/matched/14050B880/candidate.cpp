// A vector's clear(): destroy each 0xD0-byte element of [begin, end), then end = begin.
struct Element_14050F580 { 
    ~Element_14050F580();   // 0x000000014050F580
char pad[0xD0]; };
struct sub_000000014050B880_Vector { char pad[0x38]; Element_14050F580* pFirst; Element_14050F580* pLast; };


// 0x000000014050B880
void sub_000000014050B880(sub_000000014050B880_Vector* pVector)
{
    Element_14050F580* pLast = pVector->pLast;
    for (Element_14050F580* p = pVector->pFirst; p != pLast; ++p)
    {
        p->~Element_14050F580();
    }
    pVector->pLast = pVector->pFirst;
}
