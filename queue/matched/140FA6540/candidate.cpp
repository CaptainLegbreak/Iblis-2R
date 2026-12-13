struct Event_140FA6540
{
	char aData[0x10];
};

struct Handler_140FA6540
{
	char pad08[0x10];
	Event_140FA6540 tEvent;   // +0x18

	virtual void Handle(Event_140FA6540* pEvent);
};

struct Owner_140FA6540
{
	char pad00[0x140];
	Handler_140FA6540 tHandler;   // +0x140
	char pad168[0x216 - 0x168];
	bool bNotifying;              // +0x216

	bool Notify();
};

// 0x0000000140FA6540
bool Owner_140FA6540::Notify()
{
	bNotifying = true;
	Handler_140FA6540* pHandler = &tHandler;
	pHandler->Handle(&pHandler->tEvent);
	bNotifying = false;
	return true;
}
