struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};
struct Unit2D69D0;
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) void D2COMMON_11013_ConvertMode(Unit2D69D0* pUnit, int* pUnitType, int* pClassId, int* pMode);   // 0x000000014024CFD0

struct Fields_1404AE600
{
    int aValues[3]; union { void* pNone; int nNone; };

    int Get(int nField) const { return aValues[nField]; }
};
inline int UNITS_GetUnitType(const D2UnitStrc* pUnit) 
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline unsigned int UNITS_GetClassId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return (unsigned int)-1;
    // non-original: read through a copy, which leaves its 16 bytes in the frame; the original's frame holds a fifth argument
    // that 0x14024CFD0 never reads and that link-time code generation dropped.
    return pUnit->dwClassId;
}
struct Record_1400670E0
{
    char unk0x000[0x3D];
    unsigned char nMonStatsFlags;           // 0x3D
    char unk0x03E[0x1FC - 0x3E];
};
struct D2DataTablesStrc
{
    char unk0x000[0xF58];
    Record_1400670E0* pMonStats;            // 0xF58
    unsigned long long nMonStats;           // 0xF60
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
inline D2DataTablesSlotStrc GetSlot(unsigned char n) { return g_aDataTables[n]; }
inline const Record_1400670E0* DATATBLS_GetMonStats(unsigned char nVersion, int nId)
{
    if (nId < 0)
        return nullptr;
    const D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if ((unsigned long long)nId >= pTables->nMonStats)
        return nullptr;
    return &pTables->pMonStats[nId];
}

struct Tokens_1404AE190;
const char* sub_00000001404AE190(Tokens_1404AE190* pTokens, D2UnitStrc* pUnit, int nUnitType, int nClassId);   // 0x00000001404AE190
void* sub_00000001404AE100(void* pArg1, int nArg2);   // 0x00000001404AE100
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
struct String_1400357E0;
String_1400357E0* sub_000000014005ECC0(String_1400357E0* pString, const char* pFormat, ...);   // 0x000000014005ECC0
extern const char g_debug[];   // 0x0000000141568C30

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_14025D300
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    #define CAP nCapacity = 0x800000000000009Aull
    #define OWN (nCapacity & 0x8000000000000000ull)
    char aBuffer[0x9B];                     // 0x18

    String_14025D300()
    {
        nSize = 0;
        pData = aBuffer;
        *pData = 0;
        CAP;
    }
    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    String_14025D300(const char* pText);    // 0x0000000140064800
    ~String_14025D300()
    {
        if (!OWN)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct ObjectToken_1404AE600
{
    const char* szToken;                    // 0x00
    char unk0x08[0x30];
};
struct UnitTokens_1404AE600
{
    char unk0x00[0xC0];
    ObjectToken_1404AE600* pObjects;        // 0xC0
    unsigned long long nObjects;            // 0xC8

    String_14025D300 GetPath(D2UnitStrc* pUnit);   // 0x00000001404AE600
};

// The file that describes a unit's model: the folder of its kind, its token and .json.
// 0x00000001404AE600
String_14025D300 UnitTokens_1404AE600::GetPath(D2UnitStrc* pUnit)
{
    int nUnitType = UNITS_GetUnitType(pUnit);
    unsigned int nClassId = UNITS_GetClassId(pUnit);
    int nMode = 0;
    D2COMMON_11013_ConvertMode((Unit2D69D0*)pUnit, &nUnitType, (int*)&nClassId, &nMode);
    String_14025D300 tPath;
    switch (nUnitType)
    {
    case 0:
        sub_0000000140084AD0(&tPath, "%s/%s/", "data/hd/character", "player");
        break;
    case 1:
    {
        const Record_1400670E0* pMonStats = DATATBLS_GetMonStats(3, nClassId);
        if (pMonStats)
            sub_0000000140084AD0(&tPath, "%s/%s/", "data/hd/character", pMonStats->nMonStatsFlags & 1 ? "npc" : "enemy");
        break;
    }
    case 4:
        sub_0000000140084AD0(&tPath, "%s/%s/", "data/hd/items", (const char*)sub_00000001404AE100(0 /* never read; the original value isn't known */, nClassId));
        break;
    case 2:
        sub_0000000140084AD0(&tPath, "%s/%s/", "data/hd/objects", (unsigned long long)(int)nClassId < nObjects ? pObjects[(int)nClassId].szToken : g_debug);
        break;
    case 3:
        sub_0000000140084AD0(&tPath, "%s/", "data/hd/missiles");
        break;
    case 5:
        sub_0000000140084AD0(&tPath, "%s/", "data/hd/roomtiles");
        break;
    default:
        return String_14025D300("[default_unit]");
    }
    sub_000000014005ECC0((String_1400357E0*)&tPath, "%s.json", sub_00000001404AE190((Tokens_1404AE190*)this, pUnit, nUnitType, nClassId));
    return tPath;
}
