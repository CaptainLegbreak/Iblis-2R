struct Unit;

struct StringView_1401EB9D0
{
	const char* pData;          // 0x00
	unsigned long long nSize;   // 0x08
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern char g_0000000141F8CE60[];   // 0x0000000141F8CE60
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
int sub_0000000140285710();   // 0x0000000140285710
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
void sub_00000001401EC160(void* pTarget, void* pKey, int nValue);   // 0x00000001401EC160

// Sets "GoldMax" to 2,500,000, scaled by the player's multiplier when asked, and returns the target.
// 0x00000001401EB9D0
void* sub_00000001401EB9D0(bool bScaled)
{
	// both paths look the player up first, as retail does
	int nGoldMax;
	if (bScaled)
	{
		sub_0000000140073B10(g_PlayerIndex);
		nGoldMax = sub_0000000140285710() * 2500000;
	}
	else
	{
		sub_0000000140073B10(g_PlayerIndex);
		nGoldMax = 2500000;
	}
	StringView_1401EB9D0 tName = { "GoldMax", 7 };
	sub_00000001401EC160(g_0000000141F8CE60, sub_00000001404C3C50(&tName), nGoldMax);
	return g_0000000141F8CE60;
}
