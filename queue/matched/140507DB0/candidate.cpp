// A vector's clear(): destroy each 0x88-byte element of [begin, end), then end = begin.
struct Object_14050EB30 { 
    ~Object_14050EB30();   // 0x000000014050EB30
char pad[0x88]; };
struct sub_0000000140507DB0_Vector { char pad[0x38]; Object_14050EB30* pFirst; Object_14050EB30* pLast; };


// 0x0000000140507DB0
void sub_0000000140507DB0(sub_0000000140507DB0_Vector* pVector)
{
    Object_14050EB30* pLast = pVector->pLast;
    for (Object_14050EB30* p = pVector->pFirst; p != pLast; ++p)
    {
        p->~Object_14050EB30();
    }
    pVector->pLast = pVector->pFirst;
}
