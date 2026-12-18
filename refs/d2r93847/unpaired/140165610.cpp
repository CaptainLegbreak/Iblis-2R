// UnitInspector.cpp: assigns a C string to a blz string (the empty string skips the length scan) and returns it.

struct LootFilterString;

extern "C" unsigned long long strlen(const char* szText);
void sub_0000000140080CF0_Assign(LootFilterString* pString, const char* pData, unsigned long long nLength);   // 0x0000000140080CF0

// 0x0000000140165610
LootFilterString* sub_0000000140165610(LootFilterString* pString, const char* szText)
{
    sub_0000000140080CF0_Assign(pString, szText, *szText ? strlen(szText) : 0);
    return pString;
}
