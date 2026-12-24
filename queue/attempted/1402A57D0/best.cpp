#include "D2Assert.h"
// Complete permitted HoradricCube_00668510.cpp output parser and helpers; current exact wrapper2EE110 and fullCubeMain loader prove the ordinary recipe-output role.
// Current89B output adds context flags, token-level byte and RedPortal. All primary parsing/status branches retained.
using Size=unsigned long long;
extern "C" Size strlen(const char*);
extern "C" Size strcspn(const char*,const char*);
#pragma intrinsic(strlen)
int sub_00000001414E7C80(const char*); // 0x00000001414E7C80
// Actual atoi role independently confirmed by exact CubeMainParam2EE140 primary numeric branch; no runtime body work.
struct Pair_140761FF0{unsigned int nKey;int nValue;};struct Table_140761FF0{Pair_140761FF0*pEntries;Size nCount;};
int sub_0000000140761FF0(const Table_140761FF0*,unsigned int); // 0x0000000140761FF0
int sub_00000001407622C0(void*,const char*); // 0x00000001407622C0
// iblis: differs fullprimaryFOG name-link index returns int and current parser tests wholeEAX, as independently accepted by exact Param2EE140.
#pragma pack(push,1)
struct D2CubeParam{int nMod;short nModParam,nModMin,nModMax;unsigned char nModChance,pad;};
struct D2CubeOutputItem{unsigned int dwContextFlags;unsigned short wItemFlags,wBaseItemId,wItemID;unsigned char nQuality,nQuantity,nTokenLevel,nType,nLvl,nPLvl,nILvl;unsigned short wPrefixId[3],wSuffixId[3];D2CubeParam params[5];};
#pragma pack(pop)
static_assert(sizeof(D2CubeOutputItem)==89,"actual output wrapper stride and currentCubeMainschema");
struct Unique{char beforeCode[40];unsigned code;char beforeLevel[12];unsigned char level;char tail[291];};
struct SetItem{char beforeCode[40];unsigned code;char beforeLevel[8];unsigned short level;char tail[406];};
static_assert(sizeof(Unique)==348&&sizeof(SetItem)==460,"actual currentUnique/Set schema extents");
struct Item{unsigned char data[448];};
template<class T>struct Rows{T*data;Size size,capacity;};
struct Tables{char beforeItems[0x258];Table_140761FF0*itemLink;char beforeTypes[0x1360-0x260];Table_140761FF0*typesLink;char beforeSets[0x13C0-0x1368];void*setLink;Rows<SetItem>sets;void*uniqueLink;Rows<Unique>unique;char beforeItemsData[0x15C0-0x1400];Item*items;};
static_assert(sizeof(Tables)==0x15C8,"actual last item-data pointer at15C0");
struct D2DataTablesSlotStrc{Tables*table;void*other;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual16B slots and source-proven item/type/unique/set fields.
__forceinline Tables*GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].table;}
static const char gszComma[]=",";static const char gszEqualComma[]="=,";
// non-original: explicit ASCII equality views for the primary's _stricmp/strcmp-only-equality uses; native recipe tokens/literals are ASCII.
__forceinline unsigned char LowerASCII(unsigned char c){return static_cast<unsigned>(static_cast<signed char>(c)-'A')<=25?static_cast<unsigned char>(c+32):c;}
__forceinline bool EqualNoCase(const char*a,const char*b){unsigned x,y;do{x=LowerASCII(static_cast<unsigned char>(*a++));y=LowerASCII(static_cast<unsigned char>(*b++));}while(x&&x==y);return x==y;}
template<Size N>__forceinline bool EqualLiteral(const char*text,const char(&literal)[N]){for(Size i=0;i<N;++i){if(text[i]!=literal[i])return false;}return true;}
__forceinline void DATATBLS_MakeCubeItemCode(const char* szText, char* szCode)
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

__forceinline char* DATATBLS_NextSetToken(char** ppString, const char* szSet)
{
    char* szToken = *ppString;
    *ppString += strcspn(szToken, szSet);
    if (**ppString)
    {
        **ppString = 0;
        ++*ppString;
    }
    else
    {
        *ppString = 0;
    }
    return szToken;
}

__forceinline int DATATBLS_NextSetTokenInt(char** ppString, const char* szSet)
{
    char* szToken = *ppString;
    *ppString += strcspn(szToken, szSet);
    if (**ppString)
    {
        **ppString = 0;
        ++*ppString;
    }
    else
    {
        *ppString = 0;
    }
    return sub_00000001414E7C80(szToken);
}

__forceinline int DATATBLS_StringToCode(const char* szText)
{
    int nCode;
    DATATBLS_MakeCubeItemCode(szText, (char*)&nCode);
    return nCode;
}

// Complete primary ItemTbls.cpp669 GetItemRecordFromItemCode, including its actual pointer result and failure output=0.
__forceinline Item*FindItem(unsigned char version,unsigned code,int*out){auto t=GetTables(version);int index=sub_0000000140761FF0(t->itemLink,code);if(index<0){*out=0;return nullptr;}*out=index;return t->items+index;}
__forceinline int DATATBLS_CubeTryItemCode(unsigned char version,D2CubeOutputItem*out,char*text){int index;if(strlen(text)<=4&&FindItem(version,DATATBLS_StringToCode(text),&index)){out->nType=0xFC;out->wBaseItemId=static_cast<unsigned short>(index);return 1;}return 0;}
__forceinline int DATATBLS_CubeParseItemName(D2CubeOutputItem*out,char*text){
 if(EqualNoCase(text,"Cow Portal")){out->nType=1;return 1;}
 if(EqualNoCase(text,"Pandemonium Portal")){out->nType=2;return 1;}
 if(EqualNoCase(text,"Pandemonium Finale Portal")){out->nType=3;return 1;}
 if(EqualNoCase(text,"Red Portal")){out->nType=4;return 1;}
 if(EqualLiteral(text,"usetype")){out->nType=0xFF;return 1;}
 if(EqualLiteral(text,"useitem")){out->nType=0xFE;return 1;}
 return 0;
}
__forceinline int DATATBLS_CubeLookupItem(unsigned char version,Tables*t,D2CubeOutputItem*out,char*text){
 int index;
 if(strlen(text)<=4&&(index=sub_0000000140761FF0(t->typesLink,DATATBLS_StringToCode(text)))>=0){out->nType=0xFD;out->wBaseItemId=static_cast<unsigned short>(index);return 1;}
 index=-1;if(t->uniqueLink)index=sub_00000001407622C0(t->uniqueLink,text);
 if(index>=0){int item;FindItem(version,t->unique.data[index].code,&item);out->wItemFlags|=8;out->nType=0xFC;out->nQuality=7;out->wItemID=static_cast<unsigned short>(index+1);out->wBaseItemId=static_cast<unsigned short>(item);out->nILvl=t->unique.data[index].level;return 1;}
 index=-1;if(t->setLink)index=sub_00000001407622C0(t->setLink,text);
 if(index>=0){int item;FindItem(version,t->sets.data[index].code,&item);out->wItemFlags|=8;out->nType=0xFC;out->nQuality=5;out->wItemID=static_cast<unsigned short>(index+1);out->wBaseItemId=static_cast<unsigned short>(item);out->nILvl=static_cast<unsigned char>(t->sets.data[index].level);}
 return 0;
}
int sub_00000001402A57D0(unsigned char,D2CubeOutputItem*,char*,int); // 0x00000001402A57D0
// iblis: differs fullnative returns integer status (explicit EAX0/1) and reads onlyCL dataset; exact wrapper's older void(void*,Name89*,constchar*,int) ignores status. Same physical inputs/output89 stride, mutable source buffer as complete primary parser.
// 0x00000001402A57D0
int sub_00000001402A57D0(unsigned char version,D2CubeOutputItem* pInput,char* szInput,int flags)
{
    pInput->dwContextFlags=flags;
    char* szText = szInput;
    if (*szText == '"')
    {
        ++szText;
    }

    for (char* pChar = szText; *pChar; ++pChar)
    {
        if (*pChar == '"')
        {
            *pChar = 0;
        }
    }

    char* szNext = szText + strcspn(szText, gszComma);
    if (*szNext)
    {
        *szNext = 0;
        ++szNext;
    }
    else
    {
        szNext = 0;
    }

    bool parsed=DATATBLS_CubeParseItemName(pInput,szText)||DATATBLS_CubeTryItemCode(version,pInput,szText);
    auto tables=GetTables(version);
    if (!parsed && !DATATBLS_CubeLookupItem(version,tables,pInput,szText))
    {
        return 0;
    }

    if (szNext)
    {

        unsigned short* pSuffix = pInput->wSuffixId;
        unsigned short* pPrefix = pInput->wPrefixId;
        do
        {
            char* szToken = DATATBLS_NextSetToken(&szNext, gszEqualComma);
            if (!szToken)
            {
                break;
            }

            if (EqualLiteral(szToken, "qty"))
            {
                pInput->nQuantity = DATATBLS_NextSetTokenInt(&szNext, gszComma);
            }
            else if (EqualLiteral(szToken, "pre"))
            {
                *pPrefix = DATATBLS_NextSetTokenInt(&szNext, gszComma);
                ++pPrefix;
            }
            else if (EqualLiteral(szToken, "suf"))
            {
                *pSuffix = DATATBLS_NextSetTokenInt(&szNext, gszComma);
                ++pSuffix;
            }
            else if (EqualLiteral(szToken, "low"))
            {
                pInput->nQuality = 1;
            }
            else if (EqualLiteral(szToken, "nor"))
            {
                pInput->nQuality = 2;
            }
            else if (EqualLiteral(szToken, "hiq"))
            {
                pInput->nQuality = 3;
            }
            else if (EqualLiteral(szToken, "mag"))
            {
                pInput->nQuality = 4;
            }
            else if (EqualLiteral(szToken, "set"))
            {
                pInput->nQuality = 5;
            }
            else if (EqualLiteral(szToken, "rar"))
            {
                pInput->nQuality = 6;
            }
            else if (EqualLiteral(szToken, "uni"))
            {
                pInput->nQuality = 7;
            }
            else if (EqualLiteral(szToken, "crf"))
            {
                pInput->nQuality = 8;
            }
            else if (EqualLiteral(szToken, "tmp"))
            {
                pInput->nQuality = 9;
            }
            else if (EqualLiteral(szToken, "eth"))
            {
                pInput->wItemFlags |= 4;
            }
            else if (EqualLiteral(szToken, "sock"))
            {
                pInput->wItemFlags |= 2;
                pInput->nQuantity = DATATBLS_NextSetTokenInt(&szNext, gszComma);
            }
            else if (EqualLiteral(szToken, "mod"))
            {
                pInput->wItemFlags |= 1;
            }
            else if (EqualLiteral(szToken, "uns"))
            {
                pInput->wItemFlags |= 0x10;
            }
            else if (EqualLiteral(szToken, "rem"))
            {
                pInput->wItemFlags |= 0x20;
            }
            else if (EqualLiteral(szToken, "reg"))
            {
                pInput->wItemFlags |= 0x40;
                pInput->nType = 0xFF;
            }
            else if (EqualLiteral(szToken, "exc"))
            {
                pInput->wItemFlags |= 0x80;
            }
            else if (EqualLiteral(szToken, "eli"))
            {
                pInput->wItemFlags |= 0x100;
            }
            else if (EqualLiteral(szToken, "rep"))
            {
                pInput->wItemFlags |= 0x200;
            }
            else if (EqualLiteral(szToken, "rch"))
            {
                pInput->wItemFlags |= 0x400;
            }
            else if(EqualLiteral(szToken,"lvl")){pInput->nTokenLevel=DATATBLS_NextSetTokenInt(&szNext,gszComma);}
            else
            {
                break;
            }
        }
        while (szNext);
    }

    return 1;
}

