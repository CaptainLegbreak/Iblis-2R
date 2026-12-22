// The listener for a unit's name record: reads the record, copies its name to the component that shows it when the game's
// kind asks for one of the record's kinds, and drops the record again.
#include <intrin.h>

struct Registry_140834370;
struct Reader_1406EF1C0
{
    void* pStream;                              // 0x00
};
struct Value_1406EF1C0
{
    void* pValue;                               // 0x00
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
struct String_14082AEF0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08

    String_14082AEF0& operator=(const String_14082AEF0& t)
    {
        if (this != &t)
            sub_0000000140069E00(this, t.pData, t.nSize);
        return *this;
    }
};
struct Component_140834370_
{
    unsigned int nKinds;                        // 0x00
    String_14082AEF0 sName;                     // 0x08
};
Component_140834370_& sub_0000000140834370(Registry_140834370& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x0000000140834370
struct Registry_1408342B0;
void sub_00000001408342B0(Registry_1408342B0* pRegistry, unsigned int nEntity);   // 0x00000001408342B0

struct Shown_14082AEF0
{
    String_14082AEF0 sName;                     // 0x00
    char unk0x10[0xC8 - 0x10];
};
// EnTT storage: a paged sparse set of entities with one component per entity.
struct Pool_1406F8E90
{
    void* pVtbl;                                // 0x00
    unsigned int** ppPages;                     // 0x08
    unsigned int** ppPagesEnd;                  // 0x10
    char unk0x18[0x20];
    Shown_14082AEF0* pValues;                   // 0x38

    bool Contains(unsigned int n) const
    {
        const unsigned long long nPage = (n >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][n & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    Shown_14082AEF0* TryGet(unsigned int n) { return Contains(n) ? &pValues[ppPages[(n >> 8) & 0xFFF][n & 0xFF]] : nullptr; }
};
struct Registry_1406F8E90
{
    Pool_1406F8E90& Assure();   // 0x00000001406F8E90
};
struct Kind_1404C2950
{
    char aData[0xA8];
};
unsigned int sub_00000001404C2950(Kind_1404C2950* pKind);   // 0x00000001404C2950
extern Kind_1404C2950 g_0000000141E29D18[];   // 0x0000000141E29D18
extern int g_0000000141DE1624;   // 0x0000000141DE1624

// 0x000000014082AEF0
void sub_000000014082AEF0(Registry_140834370& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Value_1406EF1C0 tCopy = tValue;
    Component_140834370_& tRecord = sub_0000000140834370(tRegistry, nEntity, tReader, tCopy);
    if (Shown_14082AEF0* pShown = reinterpret_cast<Registry_1406F8E90&>(tRegistry).Assure().TryGet(nEntity))
    {
        if (tRecord.nKinds & sub_00000001404C2950(&g_0000000141E29D18[(unsigned int)g_0000000141DE1624]))
        {
            pShown->sName = tRecord.sName;
        }
        sub_00000001408342B0(reinterpret_cast<Registry_1408342B0*>(&tRegistry), nEntity);
    }
}
