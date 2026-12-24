struct Unit;

struct StringView_1401A9400
{
	const char* pData;          // 0x00
	unsigned long long nSize;   // 0x08
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141E9DA50[];   // 0x0000000141E9DA50
Unit* sub_000000014006B290(int);   // 0x000000014006B290
int sub_000000014023E720();   // 0x000000014023E720
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
void sub_00000001401A9B90(void* pTarget, void* pKey, int nValue);   // 0x00000001401A9B90

// Sets "GoldMax" to 2,500,000, scaled by the player's multiplier when asked, and returns the target.
// 0x00000001401A9400
void* sub_00000001401A9400(bool bScaled)
{
	// both paths look the player up first, as retail does
	int nGoldMax;
	if (bScaled)
	{
		sub_000000014006B290(g_PlayerIndex);
		nGoldMax = sub_000000014023E720() * 2500000;
	}
	else
	{
		sub_000000014006B290(g_PlayerIndex);
		nGoldMax = 2500000;
	}
	StringView_1401A9400 tName = { "GoldMax", 7 };
	sub_00000001401A9B90(g_0000000141E9DA50, sub_0000000140477D70(&tName), nGoldMax);
	return g_0000000141E9DA50;
}
