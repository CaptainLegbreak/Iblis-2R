struct Check_1412A38D0
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual bool IsAllowed();
};

struct Defaults_1412A38D0
{
	char pad00[0x30];
	Check_1412A38D0* pCheck;   // +0x30
};

extern Defaults_1412A38D0* g_0000000141E10450;   // 0x0000000141E10450

struct Settings_1412A38D0
{
	char pad00[0x10];
	unsigned int nFlags;   // +0x10
	char pad14[0x1C];
	Check_1412A38D0* pCheck;   // +0x30

	Check_1412A38D0* GetCheck() const { return pCheck ? pCheck : g_0000000141E10450->pCheck; }
	bool HasFlag(int nFlag) const { return (nFlags >> nFlag) & 1; }
	bool IsAllowed() const;
};

// 0x00000001412A38D0
bool Settings_1412A38D0::IsAllowed() const
{
	return !HasFlag(6) || GetCheck()->IsAllowed();
}
