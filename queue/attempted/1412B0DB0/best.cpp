struct EventSink_1412B0DB0
{
	virtual void Slot00();
	virtual void Slot08();
	virtual void Slot10();
	virtual void Slot18();
	virtual void Slot20();
	virtual void Post(unsigned int nHash, int nKind, int nId, void* pData, void* pContext);
};

extern EventSink_1412B0DB0* g_0000000141EBC5B8;   // 0x0000000141EBC5B8

// 0x00000001412B0DB0
void sub_00000001412B0DB0(int nId, void* pData, void* pContext)
{
	g_0000000141EBC5B8->Post(0x8E8F5FB0, 1, nId, pData, pContext);
}
