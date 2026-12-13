struct EventSink
{
	virtual void Slot00();
	virtual void Slot08();
	virtual void Slot10();
	virtual void Slot18();
	virtual void Slot20();
	virtual void Post(unsigned int nHash, int nKind, int nId, void* pData, void* pContext);
};

// The sink is reached through a global holder: with a plain global pointer the compiler hoists the load and
// reads the vtable into r10 (50 bytes); through the holder's member it schedules as the original does.
struct EventSinkHolder
{
	EventSink* pSink;
};

extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

// 0x00000001412ACE10
void sub_00000001412ACE10(int nId, void* pData, void* pContext)
{
	g_0000000141EBC5B8.pSink->Post(0x62DA0891, 30, nId, pData, pContext);
}
