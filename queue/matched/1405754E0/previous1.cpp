// Swaps two 0x250-byte elements of the vector by index through a temporary copy.
struct sub_00000001405753E0_Element { char pad[0x250]; };
struct sub_00000001405753E0_Vector { char pad[0x38]; sub_00000001405753E0_Element* pFirst; sub_00000001405753E0_Element* pLast; };

void sub_000000014057D030(sub_00000001405753E0_Element* pElement, const sub_00000001405753E0_Element* pOther);   // 0x000000014057D030
void sub_000000014057D2D0(sub_00000001405753E0_Element* pElement, const sub_00000001405753E0_Element* pOther);   // 0x000000014057D2D0
void sub_000000014057D210(sub_00000001405753E0_Element* pElement);   // 0x000000014057D210

// 0x00000001405754E0
void sub_00000001405754E0(sub_00000001405753E0_Vector* pVector, unsigned long long nFirst, unsigned long long nSecond)
{
    sub_00000001405753E0_Element* pFirst = &pVector->pFirst[nFirst];
    sub_00000001405753E0_Element* pSecond = &pVector->pFirst[nSecond];
    sub_00000001405753E0_Element tTemp;
    sub_000000014057D030(&tTemp, pFirst);
    sub_000000014057D2D0(pFirst, pSecond);
    sub_000000014057D2D0(pSecond, &tTemp);
    sub_000000014057D210(&tTemp);
}
