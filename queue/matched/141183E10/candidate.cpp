// Ported by tools/clone_port.py from the verified 0x00000001412A38D0 (Settings_1412A38D0::IsAllowed): the same code once relocations are masked.
struct Check_1412A38D0
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual bool sub_0000000141183E10();
};

struct Defaults_1412A38D0
{
	char pad00[0x30];
	Check_1412A38D0* pCheck;   // +0x30
};

extern Defaults_1412A38D0* g_0000000141E0F880;   // 0x0000000141E0F880
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Settings_1412A38D0
{
	char pad00[0x10];
	unsigned int nFlags;   // +0x10
	char pad14[0x1C];
	Check_1412A38D0* pCheck;   // +0x30

	Check_1412A38D0* GetCheck() const { return pCheck ? pCheck : g_0000000141E0F880->pCheck; }
	bool HasFlag(int nFlag) const { return (nFlags >> nFlag) & 1; }
	bool sub_0000000141183E10() const;
};

// 0x0000000141183E10
bool Settings_1412A38D0::sub_0000000141183E10() const
{
	return !HasFlag(6) || GetCheck()->sub_0000000141183E10();
}
