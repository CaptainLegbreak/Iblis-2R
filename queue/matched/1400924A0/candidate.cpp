struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with a 16-byte inline buffer.
struct String_1400924A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400924A0()
    {
        nSize = 0; pData = aBuffer; pData[0] = 0; nCapacity = 15; bNotOwned = 1;
    }
    __forceinline String_1400924A0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline String_1400924A0(String_1400924A0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            other.nSize = 0; other.pData = other.aBuffer; nCapacity = other.nCapacity;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
        {
            sub_000000014005CDB0((String_1400357E0*)this, (const char*)other.pData, other.nSize);
        }
    }
    __forceinline ~String_1400924A0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

static __forceinline const char* FindText(const char* p, unsigned long long n) { const StringView_1401A9400 tKey(p, n); return (const char*)sub_0000000140477D70(&tKey); }
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    char pad000[0x88];
    StatList* stats;                    // 0x088
    char pad090[0x1BD - 0x90];
    unsigned char version;                  // 0x1BD
};
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x000000014020E750
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00

static __forceinline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* const pRecord = sub_00000001400DD5D0(pUnit->version, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return sub_000000014020BB00(pUnit->stats, (nStat << 16) + nLayer, pRecord);
}

static __forceinline bool STAT_IsFixed(int nStat) { return nStat == 7 || nStat == 9 || nStat == 11; }

// The "base value" line of a stat's tooltip, when the unit's current value is above its base; otherwise an empty text.
// 0x00000001400924A0
String_1400924A0 sub_00000001400924A0(D2UnitStrc* pUnit, int nStat)
{
    if (nStat == -1)
        return String_1400924A0("", 0);
    int nValue = STATLIST_UnitGetStatValue(pUnit, nStat, 0);
    int nBase = STATLIST_GetUnitBaseStat(pUnit, nStat, 0);
    if (nStat == 7)
    {
        nValue >>= 8;
        nBase >>= 8;
    }
    else if (nStat == 9)
    {
        nValue >>= 8;
        nBase >>= 8;
    }
    else if (nStat == 11)
    {
        nValue >>= 8;
        nBase >>= 8;
    }
    
    if (nValue > nBase)
    {
        String_1400924A0 sText;
        const StringView_1401A9400 tKey("TooltipBaseValue", 16);
        sub_0000000140084AD0(&sText, (const char*)sub_0000000140477D70(&tKey), nBase);
        return sText;
    }
    return String_1400924A0("", 0);
}
