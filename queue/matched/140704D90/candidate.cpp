// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec140704D90
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Element_140705F70;
void sub_0000000140705F70(Element_140705F70* pFirst, Element_140705F70* pLast);   // 0x0000000140705F70

// 0x0000000140704D90
void sub_0000000140704D90(Vec140704D90* pVec)
{
    sub_0000000140705F70((Element_140705F70*)pVec->pBegin, (Element_140705F70*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
