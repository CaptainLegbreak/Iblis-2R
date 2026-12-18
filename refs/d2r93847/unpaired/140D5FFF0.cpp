// Runs 0x140D5FBA0(object, flag); without the flag, marks the last entry of the global 0xC0-byte entry vector
// (data 0x1434F38B0, size 0x1434F38B8) as type 8 and sets its text (+0x28) to the given string.

struct LootFilterString;

struct sub_0000000140D5FFF0_Entry
{
    char _unk0x00[0x28];
    char tText[0x20];                                  // +0x28, a blz string
    char _unk0x48[0x70];
    int nType;                                         // +0xB8
    int _unk0xBC;
};

extern "C" unsigned long long strlen(const char* szText);
void sub_0000000140D5FBA0(void* pObject, bool bValue);   // 0x0000000140D5FBA0
// iblis: differs the flag is passed as a bool (movzx edx, r8b from the caller's bool); declared int elsewhere
void sub_0000000140080CF0_Assign(LootFilterString* pString, const char* pData, unsigned long long nLength);   // 0x0000000140080CF0
extern sub_0000000140D5FFF0_Entry* g_00000001434F38B0;   // 0x00000001434F38B0
extern unsigned long long g_00000001434F38B8;   // 0x00000001434F38B8

// The blz string assign from a C string (UnitInspector.cpp), inlined here.
// 0x0000000140165610
LootFilterString* sub_0000000140165610(LootFilterString* pString, const char* szText)
{
    sub_0000000140080CF0_Assign(pString, szText, *szText ? strlen(szText) : 0);
    return pString;
}

// 0x0000000140D5FFF0
void sub_0000000140D5FFF0(void* pObject, const char* szText, bool bFlag)
{
    sub_0000000140D5FBA0(pObject, bFlag);
    if (!bFlag)
    {
        sub_0000000140D5FFF0_Entry& tEntry = g_00000001434F38B0[g_00000001434F38B8 - 1];
        tEntry.nType = 8;
        sub_0000000140165610(reinterpret_cast<LootFilterString*>(tEntry.tText), szText);
    }
}
