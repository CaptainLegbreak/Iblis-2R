struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    String_14007A040& operator=(String_14007A040&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
    ~String_14007A040()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};
struct StatList;
struct StatRecord;
struct Unit
{
    char pad000[0x88];
    StatList* stats;                        // 0x088
    char pad090[0x1BD - 0x90];
    unsigned char version;                  // 0x1BD
};
struct UI
{
    char pad000[0xB9];
    bool bEnabled;                          // 0x0B9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern bool g_0000000141DDF010;   // 0x0000000141DDF010
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int BaseStat(StatList*, int, StatRecord*);   // 0x000000014020BB00

struct OptionalInt_140C567B0
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    OptionalInt_140C567B0() : bHasValue(false) {}
    OptionalInt_140C567B0(const int& n) : nValue(n), bHasValue(true) {}
};
struct Object;
void sub_00000001405FE410(Object* pObject, int nFirst, int nSecond, const OptionalInt_140C567B0& tThird, const OptionalInt_140C567B0& tFourth);   // 0x00000001405FE410
void sub_00000001405FD830(void* pObject);   // 0x00000001405FD830

struct StatButton_140C43BC0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual String_14007A040 GetText();     // +0xC0

    char pad008[0x9D8];
    String_14007A040 tText;                 // 0x9E0
    char padA08[0x80];
    int nStat;                              // 0xA88
    char padA8C[0x2C];
    int nPlainFirst;                        // 0xAB8
    int nPlainSecond;                       // 0xABC
    int nPlainThird;                        // 0xAC0
    int nMarkedFirst;                       // 0xAC4
    int nMarkedSecond;                      // 0xAC8
    int nMarkedThird;                       // 0xACC
};
inline bool GetRenderingToHD()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}
__forceinline int GetUnitBaseStat(Unit* pUnit, int nStat, unsigned short nLayer)
{
    StatRecord* const pRecord = sub_00000001400DD5D0(pUnit->version, nStat);
    if (!pRecord)
        return 0;
    StatList* const pStats = pUnit->stats;
    if (!pStats)
        return 0;
    return BaseStat(pStats, (nStat << 16) + nLayer, pRecord);
}
__forceinline void SetPictures(StatButton_140C43BC0* pThis, bool bMarked)
{
    if (bMarked)
        sub_00000001405FE410(reinterpret_cast<Object*>(pThis), pThis->nMarkedFirst, pThis->nMarkedSecond, OptionalInt_140C567B0(pThis->nMarkedThird), OptionalInt_140C567B0());
    else
        sub_00000001405FE410(reinterpret_cast<Object*>(pThis), pThis->nPlainFirst, pThis->nPlainSecond, OptionalInt_140C567B0(pThis->nPlainThird), OptionalInt_140C567B0());
}

// Shows a button beside a stat with its marked pictures while there are points to spend or its panel is open, and sets its text.
// 0x0000000140C43BC0
void sub_0000000140C43BC0(StatButton_140C43BC0* pThis)
{
    if (GetRenderingToHD())
    {
        Unit* const pPlayer = sub_000000014006B290(g_PlayerIndex);
        if (pPlayer)
        {
            switch (pThis->nStat)
            {
            case 6:
                SetPictures(pThis, g_0000000141DDF010);
                break;
            case 0:
                SetPictures(pThis, GetUnitBaseStat(pPlayer, 4, 0) > 0);
                break;
            case 2:
                SetPictures(pThis, GetUnitBaseStat(pPlayer, 5, 0) > 0);
                break;
            }
        }
    }
    pThis->tText = pThis->GetText();
    sub_00000001405FD830(pThis);
}
