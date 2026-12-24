// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec14059FB50
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Element_140548500;
void sub_0000000140548500(Element_140548500* pFirst, Element_140548500* pLast);   // 0x0000000140548500

// 0x0000000140531220
void sub_0000000140531220(Vec14059FB50* pVec)
{
    sub_0000000140548500((Element_140548500*)pVec->pBegin, (Element_140548500*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
