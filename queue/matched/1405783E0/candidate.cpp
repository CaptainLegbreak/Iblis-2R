// A vector's clear(): destroy each 0x290-byte element of [begin, end), then end = begin.
struct Owner_14057DCF0 { 
    ~Owner_14057DCF0();   // 0x000000014057DCF0
char pad[0x290]; };
struct sub_00000001405783E0_Vector { char pad[0x38]; Owner_14057DCF0* pFirst; Owner_14057DCF0* pLast; };


// 0x00000001405783E0
void sub_00000001405783E0(sub_00000001405783E0_Vector* pVector)
{
    Owner_14057DCF0* pLast = pVector->pLast;
    for (Owner_14057DCF0* p = pVector->pFirst; p != pLast; ++p)
    {
        p->~Owner_14057DCF0();
    }
    pVector->pLast = pVector->pFirst;
}
