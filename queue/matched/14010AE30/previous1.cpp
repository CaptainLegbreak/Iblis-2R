struct Value_000000014010AE30
{
	char aPad[0x488];
	char tField;                    // +0x488
};

Value_000000014010AE30* sub_000000014028B4C0();   // 0x000000014028B4C0
struct Flags_000000014010AE30
{
	bool bFirst;
	bool bSecond;
};

void sub_00000001400780C0(void* pField, const Flags_000000014010AE30* pFlags);   // 0x00000001400780C0
extern int g_00000001419D655C;   // 0x00000001419D655C

// 0x000000014010AE30
void sub_000000014010AE30()
{
	Value_000000014010AE30* pValue = sub_000000014028B4C0();
	Flags_000000014010AE30 tFlags;
	tFlags.bFirst = false;
	tFlags.bSecond = false;
	sub_00000001400780C0(&pValue->tField, &tFlags);
	g_00000001419D655C = 0;
}
