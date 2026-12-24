struct Element_140528B00;
void sub_0000000140528B00(Element_140528B00* pBegin, Element_140528B00* pEnd);   // 0x0000000140528B00
struct sub_0000000140509710_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x0000000140509710
void sub_0000000140509710(sub_0000000140509710_Vector* pVector)
{
    sub_0000000140528B00((Element_140528B00*)pVector->pFirst, (Element_140528B00*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
