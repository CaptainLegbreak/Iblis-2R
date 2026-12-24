struct Listener_1412F8270
{
	virtual void Slot0();
	virtual void Begin(int nMode);
	virtual void End();
};

struct Lock_1412F8270
{
	Listener_1412F8270* pListener;

	explicit Lock_1412F8270(Listener_1412F8270* pTarget) : pListener(pTarget) { pListener->Begin(0); }
	~Lock_1412F8270() { pListener->End(); }
};

struct Owner_1412F8270
{
	char pad00[0x40];
	Listener_1412F8270* pListener;   // +0x40

	void sub_00000001412F82B0();   // 0x00000001412F82B0
	void Update();
};

// 0x00000001412F8270
void Owner_1412F8270::Update()
{
	Lock_1412F8270 tLock(pListener);
	sub_00000001412F82B0();
}
