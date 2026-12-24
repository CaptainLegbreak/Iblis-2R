
## 2r-lanes0709-esk (esk), 2026-12-19 14:15:31

FIRST complete whole-primary source port. Full MonsterTbls1602 plus actualMakeCode659/StripQuotes1563/token helpers and complete probability-updater1451 read. CurrentTC80 fieldsclassic10/prob14,InfoVector38/count40; Info28 prefixclassic0/prob4/ID8/rowA/flagsC/sixoverridewordsE..18. Current448BItem(versionFE),348BUnique(code28),460BSet(code28) individually corroborated. Real one-pointer RecordArg639 passedbyvalue inRDX, mutablechar* parsing, currentInfo* result. Allbranches ItemCode/TCname/Unique/Set pluscomplete mul/cu/cs/cr/cm/ce/cg/ma/mg modifiers retained. Source ordinarystrchr156F468/atoi15762C0 remainopaque runtime; no thirdpartybody/unknownhelperwork. Onlysamecodepointer/argument contracts inferredfromfullprimary+currentcall sites.
Probability updater is COMPLETE primary1451 body with modernvectorfields, selectively inline at currentconstant-expansion1 Unique/Set sites; variable-expansion calls use real2B2560. No partial helper/clobber claim. Parentmetadata-condition flag40 propagated fromTC toInfo as currentbody requires. CurrentInfo-null guard preserved, bothtrue dataset asserts retained.
Fourstocklaunches/twoeffectivebodies: initial1831normalized/native1863; restoringexplicitcurrent Info-null guard inert; literalactual version>=1&&<=3 data-set getter changes1847; explicit Slot-address/GetTables boundary inert1847. NativeallsevenNV roles differbecauseours hoists globalSlot-root inNV ratherthan temporary/late per-datasetSlot, with getter zero-join/branch/loop phase differences. NOTatwo-byte raw-lengthmiss (raw1861 includes14B strippedassert setups). No EQUAL. Avoid repeated counter/type/boolean grammar; future actualcallee/lifetime evidence needed. No flags/checker/image/settings/padding/deaduses, omittedargs or fakeclobbers.
Completepreferredfullsource embeddedbelow, including correctguard andallpurehelperbodies.

`cpp
#include "D2Assert.h"
// Full primary MonsterTbls1602 ParseTreasureClassItem with current per-dataset typed tables/vector28.
// Standard strchr/atoi roles independently corroborated by primary token helpers and current call arguments;
// these runtime bodies remain opaque and are not matching targets.
using Size=unsigned long long;
extern "C" char* strchr(const char*,int); // 0x00000001414E0E28
extern "C" int atoi(const char*); // 0x00000001414E7C80
extern "C" Size strlen(const char*);
extern "C" int strcmp(const char*,const char*);
struct D2TCExInfoStrc{int nClassic,nProb;unsigned short nItemId,nTxtRow,nFlags,nMagic,nRare,nSet,nUnique,nSuperior,nNormal,reserved;};
static_assert(sizeof(D2TCExInfoStrc)==28,"current Info extent");
struct InfoVector{D2TCExInfoStrc*data;Size size,capacity;};
struct D2TCExShortStrc{unsigned short group,level;short firstSeason,lastSeason;int questFlag,questFlagEx,nClassic,nProb,nPicks,nNoDrop,nCondition;unsigned short nFlags,nQuality[6];short unknown32[3];InfoVector infos;};
static_assert(sizeof(D2TCExShortStrc)==80,"current runtime TC extent");
struct D2TCExRecordArgStrc{D2TCExShortStrc*pRecord;};
struct D2ItemsTxt{char prefix[0xFE];unsigned short wVersion;char tail[0xC0];};
struct UniqueItem{char prefix[0x28];unsigned dwCode;char tail[0x130];};
struct SetItem{char prefix[0x28];unsigned dwItemCode;char tail[0x1A0];};
static_assert(sizeof(D2ItemsTxt)==448&&sizeof(UniqueItem)==348&&sizeof(SetItem)==460,"proved individual table extents");
struct Table_140761FF0;
struct Tables{char prefix[0x258];Table_140761FF0*itemCodes;char gap260[0xDA8-0x260];void*pTreasureClassExLinker;D2TCExShortStrc*pTreasureClassEx;char gapDB8[0x13C0-0xDB8];void*pSetItemsLinker;SetItem*pSetItemsTxt;char gap13D0[0x10];void*pUniqueItemsLinker;UniqueItem*pUniqueItemsTxt;char gap13F0[0x15C0-0x13F0];D2ItemsTxt*items;};
struct Slot{Tables*tables;void*other;};extern Slot g_aDataTables[]; // 0x0000000141D259C0
// Explicit source-visible per-dataset Slot address, matching the existing module's slot-owner view.
__forceinline Slot*GetSlot(unsigned char version){D2_ASSERT(version>=1&&version<=3);return &g_aDataTables[version];}
__forceinline Tables*GetTables(unsigned char version){return GetSlot(version)->tables;}
int sub_0000000140761FF0(const Table_140761FF0*,unsigned); // 0x0000000140761FF0
int sub_00000001407622C0(void*,const char*); // 0x00000001407622C0
void sub_00000001402753F0(InfoVector*,Size); // 0x00000001402753F0
void sub_000000014026A7E0(D2TCExShortStrc*,D2TCExInfoStrc*,int,int); // 0x000000014026A7E0
__forceinline D2ItemsTxt*GetItem(unsigned char version,unsigned code,int*out){auto tables=GetTables(version);int index=sub_0000000140761FF0(tables->itemCodes,code);if(index<0){*out=0;return nullptr;}*out=index;return tables->items+index;}
// Literal full primary1440 AddInfo, actual vector resize then reloads of the possibly relocated data.
__forceinline D2TCExInfoStrc*DATATBLS_AddTreasureClassInfo(D2TCExShortStrc*record){auto index=record->infos.size;sub_00000001402753F0(&record->infos,index+1);record->infos.data[index].nClassic=record->nClassic;record->infos.data[index].nProb=record->nProb;return record->infos.data+index;}
__forceinline void DATATBLS_MakeCode(const char* szText, char* szCode)
{
    if (!szText[0])
    {
        szCode[0] = ' ';
        szCode[1] = ' ';
        szCode[2] = ' ';
        szCode[3] = ' ';
        return;
    }
    szCode[0] = szText[0];
    if (!szText[1])
    {
        szCode[1] = ' ';
        szCode[2] = ' ';
        szCode[3] = ' ';
        return;
    }
    szCode[1] = szText[1];
    if (!szText[2])
    {
        szCode[2] = ' ';
        szCode[3] = ' ';
        return;
    }
    szCode[2] = szText[2];
    if (!szText[3])
    {
        szCode[3] = ' ';
        return;
    }
    szCode[3] = szText[3];
}
__forceinline char* DATATBLS_StripQuotes(char* szText)
{
    if (*szText == '"')
        ++szText;
    for (char* p = szText; *p; ++p)
    {
        if (*p == '"')
            *p = 0;
    }
    return szText;
}
__forceinline char* DATATBLS_GetNextStringToken(char** ppString, char chSeparator)
{
    char* szToken = *ppString;
    *ppString = strchr(szToken, chSeparator);
    if (*ppString)
    {
        **ppString = 0;
        ++*ppString;
    }
    return szToken;
}
__forceinline int DATATBLS_GetNextIntToken(char** ppString, char chSeparator)
{
    char* szToken = *ppString;
    *ppString = strchr(szToken, chSeparator);
    if (*ppString)
    {
        **ppString = 0;
        ++*ppString;
    }
    return atoi(szToken);
}
// Complete primary1451 probability updater, selectively inlined only at retail constant-expansion sites.
__forceinline void UpdateProbabilityInline(D2TCExShortStrc* pTCExShort, D2TCExInfoStrc* pTCExInfo, int nProbability, int bExpansion)
{
    auto nIndex = pTCExInfo - pTCExShort->infos.data;
    int nCurrent;

    if (nIndex == pTCExShort->infos.size - 1)
    {
        nCurrent = pTCExShort->nProb - pTCExInfo->nProb;
    }
    else
    {
        nCurrent = pTCExShort->infos.data[nIndex + 1].nProb - pTCExInfo->nProb;
    }

    if (nCurrent != nProbability)
    {
        int nDiff = nProbability - nCurrent;
        pTCExShort->nProb += nDiff;
        for (Size i = nIndex + 1; i < pTCExShort->infos.size; ++i)
        {
            pTCExShort->infos.data[i].nProb += nDiff;
        }
    }

    if (!bExpansion)
    {
        if (nIndex == pTCExShort->infos.size - 1)
        {
            nCurrent = pTCExShort->nClassic - pTCExInfo->nClassic;
        }
        else
        {
            nCurrent = pTCExShort->infos.data[nIndex + 1].nClassic - pTCExInfo->nClassic;
        }

        if (nCurrent != nProbability)
        {
            int nDiff = nProbability - nCurrent;
            pTCExShort->nClassic += nDiff;
            for (Size i = nIndex + 1; i < pTCExShort->infos.size; ++i)
            {
                pTCExShort->infos.data[i].nClassic += nDiff;
            }
        }
    }
}
// 0x000000014026ACA0
D2TCExInfoStrc* sub_000000014026ACA0(unsigned char version,D2TCExRecordArgStrc tRecord,char*szText,int nProb)
{
    D2TCExInfoStrc* pTCExInfo;
    if (nProb <= 0)
    {
        return 0;
    }

    char* szNext = DATATBLS_StripQuotes(szText);
    char* szItem = DATATBLS_GetNextStringToken(&szNext, ',');

    if (strlen(szItem) <= 4)
    {
        unsigned int dwCode;
        DATATBLS_MakeCode(szItem, (char*)&dwCode);
        int nItemId;
        D2ItemsTxt* pItemsTxtRecord = GetItem(version,dwCode, &nItemId);
        if (pItemsTxtRecord)
        {
            pTCExInfo = DATATBLS_AddTreasureClassInfo(tRecord.pRecord);
            pTCExInfo->nItemId = nItemId;
            if (pItemsTxtRecord->wVersion >= 100)
            {
                pTCExInfo->nFlags |= 0x10;
            }
            sub_000000014026A7E0(tRecord.pRecord, pTCExInfo, nProb, pItemsTxtRecord->wVersion >= 100);
            goto MODIFIERS;
        }
    }

    {
        auto slot=GetSlot(version);auto tables=slot->tables;
        int nIndex = sub_00000001407622C0(tables->pTreasureClassExLinker,szItem);
        if (nIndex > 0)
        {
            pTCExInfo = DATATBLS_AddTreasureClassInfo(tRecord.pRecord);
            pTCExInfo->nFlags |= 4;
            pTCExInfo->nItemId = nIndex;
            if (!tables->pTreasureClassEx[nIndex].nClassic)
            {
                pTCExInfo->nFlags |= 0x10;
            }
            if(tables->pTreasureClassEx[nIndex].nFlags&0x40)pTCExInfo->nFlags|=0x40;
            sub_000000014026A7E0(tRecord.pRecord, pTCExInfo, nProb, tables->pTreasureClassEx[nIndex].nClassic == 0);
        }
        else if (tables->pUniqueItemsLinker && (nIndex = sub_00000001407622C0(tables->pUniqueItemsLinker,szItem)) > 0)
        {
            pTCExInfo = DATATBLS_AddTreasureClassInfo(tRecord.pRecord);
            int nUniqueItemId;
            GetItem(version,tables->pUniqueItemsTxt[nIndex].dwCode, &nUniqueItemId);
            pTCExInfo->nItemId = nUniqueItemId;
            pTCExInfo->nFlags |= 0x11;
            pTCExInfo->nTxtRow = nIndex;
            UpdateProbabilityInline(tRecord.pRecord,pTCExInfo,nProb,1);
        }
        else if (tables->pSetItemsLinker && (nIndex = sub_00000001407622C0(tables->pSetItemsLinker,szItem)) >= 0)
        {
            pTCExInfo = DATATBLS_AddTreasureClassInfo(tRecord.pRecord);
            int nSetItemId;
            GetItem(version,tables->pSetItemsTxt[nIndex].dwItemCode, &nSetItemId);
            pTCExInfo->nItemId = nSetItemId;
            pTCExInfo->nFlags |= 0x12;
            pTCExInfo->nTxtRow = nIndex;
            UpdateProbabilityInline(tRecord.pRecord,pTCExInfo,nProb,1);
        }
        else
        {
            return 0;
        }
    }

MODIFIERS:
    // Current pointer-result parser explicitly rejects an absent Info before parsing modifiers.
    if (!pTCExInfo) return nullptr;
    while (szNext)
    {
        char* szKey = szNext;
        szNext = strchr(szNext, '=');
        if (!szNext)
        {
            break;
        }
        *szNext = 0;
        ++szNext;
        if (!szNext)
        {
            break;
        }

        if (!strcmp(szKey, "mul"))
        {
            char* szValue = szNext;
            szNext = strchr(szValue, ',');
            if (szNext)
            {
                *szNext = 0;
                ++szNext;
            }
            pTCExInfo->nTxtRow = atoi(szValue);
        }
        else if (!strcmp(szKey, "cu"))
        {
            char* szValue = szNext;
            szNext = strchr(szValue, ',');
            if (szNext)
            {
                *szNext = 0;
                ++szNext;
            }
            pTCExInfo->nUnique = atoi(szValue);
        }
        else if (!strcmp(szKey, "cs"))
        {
            char* szValue = szNext;
            szNext = strchr(szValue, ',');
            if (szNext)
            {
                *szNext = 0;
                ++szNext;
            }
            pTCExInfo->nSet = atoi(szValue);
        }
        else if (!strcmp(szKey, "cr"))
        {
            pTCExInfo->nRare = DATATBLS_GetNextIntToken(&szNext, ',');
        }
        else if (!strcmp(szKey, "cm"))
        {
            pTCExInfo->nMagic = DATATBLS_GetNextIntToken(&szNext, ',');
        }
        else if (!strcmp(szKey, "ce"))
        {
            pTCExInfo->nSuperior = DATATBLS_GetNextIntToken(&szNext, ',');
        }
        else if (!strcmp(szKey, "cg"))
        {
            pTCExInfo->nNormal = DATATBLS_GetNextIntToken(&szNext, ',');
        }
        else if (!strcmp(szKey, "ma") || !strcmp(szKey, "mg"))
        {
            pTCExInfo->nTxtRow = DATATBLS_GetNextIntToken(&szNext, ',');
        }
        else
        {
            break;
        }
    }

    return pTCExInfo;
}

`
