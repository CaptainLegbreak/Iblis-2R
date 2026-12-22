struct Check_141278670
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual bool IsAllowed();
};

struct Defaults_141278670
{
	char pad00[0x28];
	Check_141278670* pCheck;   // +0x28
};

extern Defaults_141278670* g_0000000141E10290;   // 0x0000000141E10290

struct Settings_141278670
{
	char pad00[0x10];
	unsigned int nFlags;   // +0x10
	char pad14[0x14];
	Check_141278670* pCheck;   // +0x28

	Check_141278670* GetCheck() const { return pCheck ? pCheck : g_0000000141E10290->pCheck; }
	bool HasFlag(int nFlag) const { return (nFlags >> nFlag) & 1; }
	bool IsAllowed() const;
};

// 0x0000000141278670
bool Settings_141278670::IsAllowed() const
{
	return !HasFlag(3) || GetCheck()->IsAllowed();
}
