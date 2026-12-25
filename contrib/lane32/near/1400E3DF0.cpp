extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Unit;
struct Unit_000000014010F610;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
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

static __forceinline Pending_1400E3DF0* Move_1400E3DF0(const Pending_1400E3DF0* pFirst, const Pending_1400E3DF0* pLast, Pending_1400E3DF0* pTo) { const long long n = pLast - pFirst; memcpy(pTo, pFirst, n * sizeof(Pending_1400E3DF0)); return pTo + n; }
static __forceinline Pending_1400E3DF0* Move2_1400E3DF0(const Pending_1400E3DF0* pFirst, const Pending_1400E3DF0* pLast, Pending_1400E3DF0* pTo) { memcpy(pTo, pFirst, (unsigned long long)((unsigned long long)(pLast - pFirst) * sizeof(Pending_1400E3DF0))); return pTo + (pLast - pFirst); }
static __forceinline Pending_1400E3DF0* Move3_1400E3DF0(const Pending_1400E3DF0* pFirst, const Pending_1400E3DF0* pLast, Pending_1400E3DF0* pTo) { const unsigned long long n = (unsigned long long)(pLast - pFirst) * sizeof(Pending_1400E3DF0); memcpy(pTo, pFirst, n); return (Pending_1400E3DF0*)((char*)pTo + n); }
inline void Erase_1400E3DF0(Pending_1400E3DF0* pFirst, Pending_1400E3DF0* pLast)
{
    if (pFirst == pLast)
        return;
    g_0000000141D22FB8 = Move2_1400E3DF0(pLast, g_0000000141D22FB0 + g_0000000141D22FB8, pFirst) - g_0000000141D22FB0;
}

// Removes a missile: the unit when the client has it, otherwise its pending records.
// 0x00000001400E3DF0
void sub_00000001400E3DF0(const unsigned char* pPacket)
{
    const int nUnitId = *(const int*)(pPacket + 1);
    Unit* pUnit = GetUnit_140067470(nUnitId, 3);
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
