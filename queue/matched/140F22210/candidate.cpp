struct Event_140F22210
{
	char aData[0x10];
};

struct Handler_140F22210
{
	char pad08[0x10];
	Event_140F22210 tEvent;   // +0x18

	virtual void Handle(Event_140F22210* pEvent);
};

struct Owner_140F22210
{
	char pad00[0x140];
	Handler_140F22210 tHandler;   // +0x140
	char pad168[0x216 - 0x168];
	bool bNotifying;              // +0x216

	bool Notify();
};

// 0x0000000140F22210
bool Owner_140F22210::Notify()
{
	bNotifying = true;
	Handler_140F22210* pHandler = &tHandler;
	pHandler->Handle(&pHandler->tEvent);
	bNotifying = false;
	return true;
}
