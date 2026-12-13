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

// 0x00000001412B1210
void sub_00000001412B1210(int nId, void* pData, void* pContext)
{
	g_0000000141EBC5B8.pSink->Post(0x90F1F83D, 14, nId, pData, pContext);
}
