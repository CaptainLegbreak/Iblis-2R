// A vector's clear(): destroy each 0xD0-byte element of [begin, end), then end = begin.
struct Owner { char pad[0xD0]; };
struct sub_0000000140575110_Vector { char pad[0x38]; Owner* pFirst; Owner* pLast; };

void sub_000000014057CEA0(Owner*self);   // 0x000000014057CEA0

// 0x0000000140575110
void sub_0000000140575110(sub_0000000140575110_Vector* pVector)
{
    Owner* pLast = pVector->pLast;
    for (Owner* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_000000014057CEA0(p);
    }
    pVector->pLast = pVector->pFirst;
}
