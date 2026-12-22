// iblis: std:c++17
// iblis: differs its own code reads a version byte, a text, two int results and three ints, and returns whether it found the name
#include "D2Assert.h"
#include <cstring>
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_1407D2F30
{
struct Pair_1407D2F30
{
    unsigned int nKey;
    int nValue;
};

struct Table_1407D2F30
{
    Pair_1407D2F30* pEntries;
    unsigned long long nCount;
};

// Looks a key up in a table of {key, value} pairs sorted by key (binary search for the first key not below it) and
// returns its value, or -1 when the key is not there.
// 0x00000001407D2F30
static __declspec(noinline) int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey)
{
    Pair_1407D2F30* pFirst = pTable->pEntries;
    Pair_1407D2F30* pLast = pTable->pEntries + pTable->nCount;
    while (pFirst != pLast)
    {
        Pair_1407D2F30* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pTable->pEntries + pTable->nCount && pFirst->nKey == nKey)
        return pFirst->nValue;
    return -1;
}
}

namespace Known_1402C1810
{
struct Table_1407D2F30;
struct Data{char pad[0x180];Table_1407D2F30* table;};
struct Slot{Data* data;void* other;};
extern Slot g_aDataTables[]; // 0x141E14C40
// iblis: differs this unit's own types for the same values
// non-original: reconstructed scalar character-padding helper.
inline int Padded(unsigned char ch){if(!ch)return 32;return ch;}
inline unsigned PackKey(const char* text){unsigned key;char* p=reinterpret_cast<char*>(&key);if(!text[0]){p[0]=' ';p[1]=' ';p[2]=' ';p[3]=' ';return key;}p[0]=text[0];if(!text[1]){p[1]=' ';p[2]=' ';p[3]=' ';return key;}p[1]=text[1];if(!text[2]){p[2]=' ';p[3]=' ';return key;}p[2]=text[2];p[3]=Padded(text[3]);return key;}
// 0x1402C1810
static __declspec(noinline) int sub_00000001402C1810(unsigned char version,const char* text,int* out){*out=0;D2_ASSERT(version>=1&&version<=3);auto table=g_aDataTables[version].data;return Known_1407D2F30::sub_00000001407D2F30((const Known_1407D2F30::Table_1407D2F30*)table->table, (unsigned int)PackKey(text));}
}

struct Table_1407D2F30;
struct D2DataTablesStrc
{
    char aUnknown000[0x180];
    const Table_1407D2F30* pTable;          // 0x180
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

__forceinline const D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Packs a four-letter code, with spaces in place of the letters it doesn't have.
__forceinline unsigned int PackCode(const char* sz)
{
    union { unsigned int nCode; char c[4]; };
    if (!sz[0])
    {
        c[0] = ' ';
        c[1] = ' ';
        c[2] = ' ';
        c[3] = ' ';
    }
    else
    {
        c[0] = sz[0];
        if (!sz[1])
        {
            c[1] = ' ';
            c[2] = ' ';
            c[3] = ' ';
        }
        else
        {
            c[1] = sz[1];
            if (!sz[2])
            {
                c[2] = ' ';
                c[3] = ' ';
            }
            else
            {
                c[2] = sz[2];
                if (!sz[3])
                    c[3] = ' ';
                else
                    c[3] = sz[3];
            }
        }
    }
    return nCode;
}

typedef int (*Resolve_1402C0850)(unsigned char nVersion, const char* szText, int* pError);
bool sub_00000001402C0850(unsigned char nVersion, const char* szText, int* pResult, int* pError, int nUnknown20, int nUnknown28, int nUnknown30, void* pUnknown38, Resolve_1402C0850 pfnResolve);   // 0x00000001402C0850
// iblis: differs this unit's own types for the same values
int sub_00000001402C1810(unsigned char nVersion, const char* szText, int* pError);   // 0x00000001402C1810

// Resolves a name in an expression: one of the common names, or else the row of the four-letter code.
// 0x00000001402C1900
int sub_00000001402C1900(unsigned char nVersion, const char* szText, int* pError, int nUnknown20, int nUnknown28, int nUnknown30, void* pUnknown38)
{
    {
        int nCommon = 0;
        if (sub_00000001402C0850(nVersion, szText, &nCommon, pError, nUnknown20, nUnknown28, nUnknown30, pUnknown38, &sub_00000001402C1810))
            return nCommon;
    }
    const D2DataTablesStrc* pDataTables = GetDataTables(nVersion);
    unsigned int nCode = PackCode(szText);
    int nResult = Known_1407D2F30::sub_00000001407D2F30((const Known_1407D2F30::Table_1407D2F30*)pDataTables->pTable, (unsigned int)nCode);
    *pError = 0;
    return nResult;
}
