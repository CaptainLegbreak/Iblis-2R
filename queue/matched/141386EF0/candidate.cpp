struct Listener_141386EF0
{
	virtual void Slot0();
	virtual void Begin(int nMode);
	virtual void End();
};

struct Lock_141386EF0
{
	Listener_141386EF0* pListener;

	explicit Lock_141386EF0(Listener_141386EF0* pTarget) : pListener(pTarget) { pListener->Begin(0); }
	~Lock_141386EF0() { pListener->End(); }
};

struct Owner_141386EF0
{
	char pad00[0x40];
	Listener_141386EF0* pListener;   // +0x40

	void sub_0000000141386F30();   // 0x0000000141386F30
	void Update();
};

// 0x0000000141386EF0
void Owner_141386EF0::Update()
{
	Lock_141386EF0 tLock(pListener);
	sub_0000000141386F30();
}
