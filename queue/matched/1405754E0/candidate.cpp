// Swaps two 0x250-byte elements of the vector by index through a temporary copy.
struct Object_14057D2D0 { char pad[0x250]; };
struct sub_00000001405753E0_Vector { char pad[0x38]; Object_14057D2D0* pFirst; Object_14057D2D0* pLast; };

void Object_14057D030(Object_14057D2D0* pElement, const Object_14057D2D0* pOther);   // 0x000000014057D030
Object_14057D2D0* sub_000000014057D2D0(Object_14057D2D0* pThis, Object_14057D2D0* pFrom);   // 0x000000014057D2D0
void sub_000000014057D210(Object_14057D2D0* pElement);   // 0x000000014057D210

// 0x00000001405754E0
void sub_00000001405754E0(sub_00000001405753E0_Vector* pVector, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_14057D2D0* pFirst = &pVector->pFirst[nFirst];
    Object_14057D2D0* pSecond = &pVector->pFirst[nSecond];
    Object_14057D2D0 tTemp;
    Object_14057D030(&tTemp, pFirst);
    sub_000000014057D2D0(pFirst, (Object_14057D2D0*)pSecond);
    sub_000000014057D2D0(pSecond, (Object_14057D2D0*)&tTemp);
    sub_000000014057D210(&tTemp);
}
