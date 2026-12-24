extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Unit;
struct Unit_000000014010F610;
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
void sub_000000014010FEA0(Unit_000000014010F610* pUnit);   // 0x000000014010FEA0

// A pending record for a missile the client has not seen yet.
struct Pending_1400E3DF0
{
    char aData0[0x14];
    int nUnitId;                        // 0x14
    char aData18[0x64 - 0x18];
};
extern Pending_1400E3DF0* g_0000000141D22FB0;   // 0x0000000141D22FB0
// iblis: differs the records' own type here
extern unsigned long long g_0000000141D22FB8;   // 0x0000000141D22FB8

inline void Erase_1400E3DF0(Pending_1400E3DF0* pFirst, Pending_1400E3DF0* pLast)
{
    if (pFirst == pLast)
        return;
    unsigned long long nTail = g_0000000141D22FB8 - (pLast - g_0000000141D22FB0);
    memcpy(pFirst, pLast, nTail * sizeof(Pending_1400E3DF0));
    g_0000000141D22FB8 = pFirst + nTail - g_0000000141D22FB0;
}

// Removes a missile: the unit when the client has it, otherwise its pending records.
// 0x00000001400E3DF0
void sub_00000001400E3DF0(const unsigned char* pPacket)
{
    const int nUnitId = *(const int*)(pPacket + 1);
    Unit* pUnit = sub_0000000140067470(nUnitId, 3);
    if (pUnit)
    {
        sub_000000014010FEA0((Unit_000000014010F610*)pUnit);
        return;
    }
    Pending_1400E3DF0* pFirst = g_0000000141D22FB0;
    Pending_1400E3DF0* pEnd = g_0000000141D22FB0 + g_0000000141D22FB8;
    for (; pFirst != pEnd; ++pFirst)
    {
        if (pFirst->nUnitId == nUnitId)
            break;
    }
    if (pFirst != pEnd)
    {
        for (Pending_1400E3DF0* p = pFirst + 1; p != pEnd; ++p)
        {
            if (p->nUnitId != nUnitId)
                *pFirst++ = *p;
        }
    }
    Erase_1400E3DF0(pFirst, g_0000000141D22FB0 + g_0000000141D22FB8);
}
