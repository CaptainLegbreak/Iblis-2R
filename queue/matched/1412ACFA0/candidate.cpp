struct Listener_1412ACFA0
{
	virtual void Slot0();
	virtual void Begin(int nMode);
	virtual void End();
};

struct Lock_1412ACFA0
{
	Listener_1412ACFA0* pListener;

	explicit Lock_1412ACFA0(Listener_1412ACFA0* pTarget) : pListener(pTarget) { pListener->Begin(0); }
	~Lock_1412ACFA0() { pListener->End(); }
};

struct Owner_1412ACFA0
{
	char pad00[0x10];
	Listener_1412ACFA0* pListener;   // +0x10

	void sub_00000001412ACFE0();   // 0x00000001412ACFE0
	void Update();
};

// 0x00000001412ACFA0
void Owner_1412ACFA0::Update()
{
	Lock_1412ACFA0 tLock(pListener);
	sub_00000001412ACFE0();
}
