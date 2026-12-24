struct Clock_1413C6DB0
{
	void Advance(double fSeconds);   // 0x00000001413F0660
};

struct Source_1413C6DB0
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual Clock_1413C6DB0* GetClock();
};

struct Tickable_1413C6DB0
{
	virtual void Tick();
};

struct Timer_1413C6DB0 : virtual Source_1413C6DB0, virtual Tickable_1413C6DB0
{
	char pad08[0x48];
	void Tick() override;
};

// 0x00000001413C6DB0
void Timer_1413C6DB0::Tick()
{
	GetClock()->Advance(0.02);
}
