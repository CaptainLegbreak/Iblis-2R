// A vector's clear(): destroy each 0x250-byte element of [begin, end), then end = begin.
struct Object_14057D210 { 
    ~Object_14057D210();   // 0x000000014057D210
char pad[0x250]; };
struct sub_00000001405753E0_Vector { char pad[0x38]; Object_14057D210* pFirst; Object_14057D210* pLast; };


// 0x00000001405753E0
void sub_00000001405753E0(sub_00000001405753E0_Vector* pVector)
{
    Object_14057D210* pLast = pVector->pLast;
    for (Object_14057D210* p = pVector->pFirst; p != pLast; ++p)
    {
        p->~Object_14057D210();
    }
    pVector->pLast = pVector->pFirst;
}
