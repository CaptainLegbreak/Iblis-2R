struct Logger_00000001412B2170
{
	virtual void Slot0() = 0;
	virtual void Slot1() = 0;
	virtual void Slot2() = 0;
	virtual void Slot3() = 0;
	virtual void Slot4() = 0;
	virtual void Write(unsigned int nHash, int nLevel, int nArg, void* pFormat, void* pArgs) = 0;
};
extern Logger_00000001412B2170* g_0000000141EBC5B8;   // 0x0000000141EBC5B8

// 0x00000001412B2170
void sub_00000001412B2170(int nArg, void* pFormat, void* pArgs)
{
	Logger_00000001412B2170* pLogger = g_0000000141EBC5B8;
	pLogger->Write(0x798D39D1, 5, nArg, pFormat, pArgs);
}
