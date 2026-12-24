// A vector's clear(): destroy each 0x250-byte element of [begin, end), then end = begin.
struct Object_14050E800 { 
    ~Object_14050E800();   // 0x000000014050E800
char pad[0x250]; };
struct sub_00000001405069D0_Vector { char pad[0x38]; Object_14050E800* pFirst; Object_14050E800* pLast; };


// 0x00000001405069D0
void sub_00000001405069D0(sub_00000001405069D0_Vector* pVector)
{
    Object_14050E800* pLast = pVector->pLast;
    for (Object_14050E800* p = pVector->pFirst; p != pLast; ++p)
    {
        p->~Object_14050E800();
    }
    pVector->pLast = pVector->pFirst;
}
