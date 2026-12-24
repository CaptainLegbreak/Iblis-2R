// Swaps two 0x160-byte elements of the vector by index through a temporary copy.
struct Element_14052FF00
{
    char a[0x160];
};
struct Vector_140530000
{
    char unk0x00[0x38];
    Element_14052FF00* pFirst;              // 0x38
    Element_14052FF00* pLast;               // 0x40
};

void sub_00000001405332A0(Element_14052FF00* pElement, const Element_14052FF00* pOther);   // 0x00000001405332A0
void sub_0000000140533410(Element_14052FF00* pElement, const Element_14052FF00* pOther);   // 0x0000000140533410
void sub_0000000140533370(Element_14052FF00* pElement);   // 0x0000000140533370

// 0x0000000140530000
void sub_0000000140530000(Vector_140530000* pVector, unsigned long long nFirst, unsigned long long nSecond)
{
    Element_14052FF00* pFirst = &pVector->pFirst[nFirst];
    Element_14052FF00* pSecond = &pVector->pFirst[nSecond];
    Element_14052FF00 tTemp;
    sub_00000001405332A0(&tTemp, pFirst);
    sub_0000000140533410(pFirst, pSecond);
    sub_0000000140533410(pSecond, &tTemp);
    sub_0000000140533370(&tTemp);
}
