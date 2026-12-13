struct Listener_141333A70
{
	virtual void Slot0();
	virtual void Begin(int nMode);
	virtual void End();
};

struct Lock_141333A70
{
	Listener_141333A70* pListener;

	explicit Lock_141333A70(Listener_141333A70* pTarget) : pListener(pTarget) { pListener->Begin(0); }
	~Lock_141333A70() { pListener->End(); }
};

struct Owner_141333A70
{
	char pad00[0x10];
	Listener_141333A70* pListener;   // +0x10

	void sub_0000000141333AB0();   // 0x0000000141333AB0
	void Update();
};

// 0x0000000141333A70
void Owner_141333A70::Update()
{
	Lock_141333A70 tLock(pListener);
	sub_0000000141333AB0();
}
