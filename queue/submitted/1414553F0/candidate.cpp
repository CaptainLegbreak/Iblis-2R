struct Clock_1414553F0
{
	void Advance(double fSeconds);   // 0x000000014147ECA0
};

struct Source_1414553F0
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual Clock_1414553F0* GetClock();
};

struct Tickable_1414553F0
{
	virtual void Tick();
};

struct Timer_1414553F0 : virtual Source_1414553F0, virtual Tickable_1414553F0
{
	char pad08[0x48];
	void Tick() override;
};

// 0x00000001414553F0
void Timer_1414553F0::Tick()
{
	GetClock()->Advance(0.02);
}
