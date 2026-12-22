extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Unit;
struct Unit_0000000140130B20;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_0000000140131390(Unit_0000000140130B20* pUnit);   // 0x0000000140131390

// A pending record for a missile the client has not seen yet.
struct Pending_1400FFFB0
{
    char aData0[0x14];
    int nUnitId;                        // 0x14
    char aData18[0x64 - 0x18];
};
extern Pending_1400FFFB0* g_0000000141E121F0;   // 0x0000000141E121F0
// iblis: differs the records' own type here
extern unsigned long long g_0000000141E121F8;   // 0x0000000141E121F8

inline void Erase_1400FFFB0(Pending_1400FFFB0* pFirst, Pending_1400FFFB0* pLast)
{
    if (pFirst == pLast)
        return;
    unsigned long long nTail = g_0000000141E121F8 - (pLast - g_0000000141E121F0);
    memcpy(pFirst, pLast, nTail * sizeof(Pending_1400FFFB0));
    g_0000000141E121F8 = pFirst + nTail - g_0000000141E121F0;
}

// Removes a missile: the unit when the client has it, otherwise its pending records.
// 0x00000001400FFFB0
void sub_00000001400FFFB0(const unsigned char* pPacket)
{
    const int nUnitId = *(const int*)(pPacket + 1);
    Unit* pUnit = sub_000000014006DD30(nUnitId, 3);
    if (pUnit)
    {
        sub_0000000140131390((Unit_0000000140130B20*)pUnit);
        return;
    }
    Pending_1400FFFB0* pFirst = g_0000000141E121F0;
    Pending_1400FFFB0* pEnd = g_0000000141E121F0 + g_0000000141E121F8;
    for (; pFirst != pEnd; ++pFirst)
    {
        if (pFirst->nUnitId == nUnitId)
            break;
    }
    if (pFirst != pEnd)
    {
        for (Pending_1400FFFB0* p = pFirst + 1; p != pEnd; ++p)
        {
            if (p->nUnitId != nUnitId)
                *pFirst++ = *p;
        }
    }
    Erase_1400FFFB0(pFirst, g_0000000141E121F0 + g_0000000141E121F8);
}
