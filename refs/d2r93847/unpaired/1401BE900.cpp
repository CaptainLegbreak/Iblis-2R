// 0x00000001401BE900  loot filter string helper
// D2R-only (loot filter): returns an upper-case copy of a string view: a new blz::string (inline buffer of 15,
// cleared through 0x140076210, assigned through 0x140080CF0) with every character passed through toupper.

extern "C" int __cdecl toupper(int nChar);

struct LootFilterStringView
{
    const char* pData;                                 // +0x00
    unsigned long long nLength;                        // +0x08
};

struct LootFilterString;

void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210
void sub_0000000140080CF0_Assign(LootFilterString* pString, const char* pData, unsigned long long nLength);   // 0x0000000140080CF0

struct LootFilterString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    unsigned long long nCapacity;                      // +0x10
    char aBuffer[16];                                  // +0x18

    LootFilterString(const LootFilterStringView& tView)
    {
        pData = aBuffer;
        nLength = 0;
        nCapacity = 0x800000000000000F;
        pData[0] = '\0';
        sub_0000000140076210_Reserve(this, 0);
        pData[0] = '\0';
        nLength = 0;
        sub_0000000140080CF0_Assign(this, tView.pData, tView.nLength);
    }
};

// 0x00000001401BE900
LootFilterString sub_00000001401BE900(const LootFilterStringView& tView)
{
    LootFilterString tResult(tView);
    char* pEnd = tResult.pData + tResult.nLength;
    for (char* pChar = tResult.pData; pChar != pEnd; ++pChar)
    {
        *pChar = (char)toupper(*pChar);
    }

    return tResult;
}
