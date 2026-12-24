struct Element_140548360;
void sub_0000000140548360(Element_140548360* pBegin, Element_140548360* pEnd);   // 0x0000000140548360
struct sub_000000014052C820_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x000000014052C820
void sub_000000014052C820(sub_000000014052C820_Vector* pVector)
{
    sub_0000000140548360((Element_140548360*)pVector->pFirst, (Element_140548360*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
