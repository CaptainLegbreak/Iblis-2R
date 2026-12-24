// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec1406386D0
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Element_1405CCAD0;
void sub_00000001405CCAD0(Element_1405CCAD0* pFirst, Element_1405CCAD0* pLast);   // 0x00000001405CCAD0

// 0x00000001405C8D60
void sub_00000001405C8D60(Vec1406386D0* pVec)
{
    sub_00000001405CCAD0((Element_1405CCAD0*)pVec->pBegin, (Element_1405CCAD0*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
