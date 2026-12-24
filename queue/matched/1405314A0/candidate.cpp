// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec14059FDD0
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Element_140548580;
void sub_0000000140548580(Element_140548580* pFirst, Element_140548580* pLast);   // 0x0000000140548580

// 0x00000001405314A0
void sub_00000001405314A0(Vec14059FDD0* pVec)
{
    sub_0000000140548580((Element_140548580*)pVec->pBegin, (Element_140548580*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
