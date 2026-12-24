// Swaps two 0x250-byte elements of the vector by index through a temporary copy.
struct Object_14050E8C0 { char pad[0x250]; };
struct sub_00000001405069D0_Vector { char pad[0x38]; Object_14050E8C0* pFirst; Object_14050E8C0* pLast; };

void Object_14050E620(Object_14050E8C0* pElement, const Object_14050E8C0* pOther);   // 0x000000014050E620
Object_14050E8C0* sub_000000014050E8C0(Object_14050E8C0* pThis, Object_14050E8C0* pFrom);   // 0x000000014050E8C0
void sub_000000014050E800(Object_14050E8C0* pElement);   // 0x000000014050E800

// 0x0000000140506AD0
void sub_0000000140506AD0(sub_00000001405069D0_Vector* pVector, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_14050E8C0* pFirst = &pVector->pFirst[nFirst];
    Object_14050E8C0* pSecond = &pVector->pFirst[nSecond];
    Object_14050E8C0 tTemp;
    Object_14050E620(&tTemp, pFirst);
    sub_000000014050E8C0(pFirst, (Object_14050E8C0*)pSecond);
    sub_000000014050E8C0(pSecond, (Object_14050E8C0*)&tTemp);
    sub_000000014050E800(&tTemp);
}
