// Swaps two 0x290-byte elements of the vector by index through a temporary copy.
struct sub_00000001405099D0_Element { char pad[0x290]; };
struct sub_00000001405099D0_Vector { char pad[0x38]; sub_00000001405099D0_Element* pFirst; sub_00000001405099D0_Element* pLast; };

void sub_000000014050F1D0(sub_00000001405099D0_Element* pElement, const sub_00000001405099D0_Element* pOther);   // 0x000000014050F1D0
void sub_000000014050F400(sub_00000001405099D0_Element* pElement, const sub_00000001405099D0_Element* pOther);   // 0x000000014050F400
void sub_000000014050F2E0(sub_00000001405099D0_Element* pElement);   // 0x000000014050F2E0

// 0x0000000140509AD0
void sub_0000000140509AD0(sub_00000001405099D0_Vector* pVector, unsigned long long nFirst, unsigned long long nSecond)
{
    sub_00000001405099D0_Element* pFirst = &pVector->pFirst[nFirst];
    sub_00000001405099D0_Element* pSecond = &pVector->pFirst[nSecond];
    sub_00000001405099D0_Element tTemp;
    sub_000000014050F1D0(&tTemp, pFirst);
    sub_000000014050F400(pFirst, pSecond);
    sub_000000014050F400(pSecond, &tTemp);
    sub_000000014050F2E0(&tTemp);
}
