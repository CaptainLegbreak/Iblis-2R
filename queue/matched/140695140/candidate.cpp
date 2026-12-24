// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec140704D90
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Element_140696320;
void sub_0000000140696320(Element_140696320* pFirst, Element_140696320* pLast);   // 0x0000000140696320

// 0x0000000140695140
void sub_0000000140695140(Vec140704D90* pVec)
{
    sub_0000000140696320((Element_140696320*)pVec->pBegin, (Element_140696320*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
