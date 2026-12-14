// Swaps two 0x160-byte elements of the vector by index through a temporary copy.
struct Element_14059E830
{
    char a[0x160];
};
struct Vector_14059E930
{
    char unk0x00[0x38];
    Element_14059E830* pFirst;              // 0x38
    Element_14059E830* pLast;               // 0x40
};

void sub_00000001405A1BD0(Element_14059E830* pElement, const Element_14059E830* pOther);   // 0x00000001405A1BD0
void sub_00000001405A1D40(Element_14059E830* pElement, const Element_14059E830* pOther);   // 0x00000001405A1D40
void sub_00000001405A1CA0(Element_14059E830* pElement);   // 0x00000001405A1CA0

// 0x000000014059E930
void sub_000000014059E930(Vector_14059E930* pVector, unsigned long long nFirst, unsigned long long nSecond)
{
    Element_14059E830* pFirst = &pVector->pFirst[nFirst];
    Element_14059E830* pSecond = &pVector->pFirst[nSecond];
    Element_14059E830 tTemp;
    sub_00000001405A1BD0(&tTemp, pFirst);
    sub_00000001405A1D40(pFirst, pSecond);
    sub_00000001405A1D40(pSecond, &tTemp);
    sub_00000001405A1CA0(&tTemp);
}
