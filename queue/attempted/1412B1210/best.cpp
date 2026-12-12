struct EventSink_1412B1210
{
	virtual void Slot00();
	virtual void Slot08();
	virtual void Slot10();
	virtual void Slot18();
	virtual void Slot20();
	virtual void Post(unsigned int nHash, int nKind, int nId, void* pData, void* pContext);
};

extern EventSink_1412B1210* g_0000000141EBC5B8;   // 0x0000000141EBC5B8

// 0x00000001412B1210
void sub_00000001412B1210(int nId, void* pData, void* pContext)
{
	g_0000000141EBC5B8->Post(0x90F1F83D, 0xE, nId, pData, pContext);
}
