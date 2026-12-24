// The listener for a unit's name record: reads the record, copies its name to the component that shows it when the game's
// kind asks for one of the record's kinds, and drops the record again.
#include <intrin.h>

struct Registry_1407C3230;
struct Reader_14067F590
{
    void* pStream;                              // 0x00
};
struct Value_14067F590
{
    void* pValue;                               // 0x00
};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
struct String_1407B9DB0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08

    String_1407B9DB0& operator=(const String_1407B9DB0& t)
    {
        if (this != &t)
            sub_00000001400648B0(this, t.pData, t.nSize);
        return *this;
    }
};
struct Component_1407C3230_
{
    unsigned int nKinds;                        // 0x00
    String_1407B9DB0 sName;                     // 0x08
};
Component_1407C3230_& sub_00000001407C3230(Registry_1407C3230& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x00000001407C3230
struct Registry_1407C3170;
void sub_00000001407C3170(Registry_1407C3170* pRegistry, unsigned int nEntity);   // 0x00000001407C3170

struct Shown_1407B9DB0
{
    String_1407B9DB0 sName;                     // 0x00
    char unk0x10[0xC8 - 0x10];
};
// EnTT storage: a paged sparse set of entities with one component per entity.
struct Pool_140689260
{
    void* pVtbl;                                // 0x00
    unsigned int** ppPages;                     // 0x08
    unsigned int** ppPagesEnd;                  // 0x10
    char unk0x18[0x20];
    Shown_1407B9DB0* pValues;                   // 0x38

    bool Contains(unsigned int n) const
    {
        const unsigned long long nPage = (n >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][n & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    Shown_1407B9DB0* TryGet(unsigned int n) { return Contains(n) ? &pValues[ppPages[(n >> 8) & 0xFFF][n & 0xFF]] : nullptr; }
};
struct Registry_140689260
{
    Pool_140689260& Assure();   // 0x0000000140689260
};
struct Kind_140476A80
{
    char aData[0xA8];
};
unsigned int sub_0000000140476A80(Kind_140476A80* pKind);   // 0x0000000140476A80
extern Kind_140476A80 g_0000000141D3AA98[];   // 0x0000000141D3AA98
extern int g_0000000141CF2414;   // 0x0000000141CF2414

// 0x00000001407B9DB0
void sub_00000001407B9DB0(Registry_1407C3230& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Value_14067F590 tCopy = tValue;
    Component_1407C3230_& tRecord = sub_00000001407C3230(tRegistry, nEntity, tReader, tCopy);
    if (Shown_1407B9DB0* pShown = reinterpret_cast<Registry_140689260&>(tRegistry).Assure().TryGet(nEntity))
    {
        if (tRecord.nKinds & sub_0000000140476A80(&g_0000000141D3AA98[(unsigned int)g_0000000141CF2414]))
        {
            pShown->sName = tRecord.sName;
        }
        sub_00000001407C3170(reinterpret_cast<Registry_1407C3170*>(&tRegistry), nEntity);
    }
}
