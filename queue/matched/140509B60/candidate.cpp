struct Element_140528B80;
void sub_0000000140528B80(Element_140528B80* pFirst, Element_140528B80* pLast);   // 0x0000000140528B80
struct sub_0000000140509B60_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x0000000140509B60
void sub_0000000140509B60(sub_0000000140509B60_Vector* pVector)
{
    sub_0000000140528B80((Element_140528B80*)pVector->pFirst, (Element_140528B80*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
