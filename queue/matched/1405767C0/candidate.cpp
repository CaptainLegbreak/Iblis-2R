// A vector's clear(): destroy each 0x88-byte element of [begin, end), then end = begin.
struct Object_14057D540 { 
    ~Object_14057D540();   // 0x000000014057D540
char pad[0x88]; };
struct sub_00000001405767C0_Vector { char pad[0x38]; Object_14057D540* pFirst; Object_14057D540* pLast; };


// 0x00000001405767C0
void sub_00000001405767C0(sub_00000001405767C0_Vector* pVector)
{
    Object_14057D540* pLast = pVector->pLast;
    for (Object_14057D540* p = pVector->pFirst; p != pLast; ++p)
    {
        p->~Object_14057D540();
    }
    pVector->pLast = pVector->pFirst;
}
