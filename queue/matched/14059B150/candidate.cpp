struct Element_1405B6E30;
void sub_00000001405B6E30(Element_1405B6E30* pBegin, Element_1405B6E30* pEnd);   // 0x00000001405B6E30
struct sub_000000014059B150_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x000000014059B150
void sub_000000014059B150(sub_000000014059B150_Vector* pVector)
{
    sub_00000001405B6E30((Element_1405B6E30*)pVector->pFirst, (Element_1405B6E30*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
