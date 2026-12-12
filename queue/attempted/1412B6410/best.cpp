struct Logger_00000001412B6410
{
	virtual void Slot0() = 0;
	virtual void Slot1() = 0;
	virtual void Slot2() = 0;
	virtual void Slot3() = 0;
	virtual void Slot4() = 0;
	virtual void Write(unsigned int nHash, int nLevel, unsigned long long nArg, void* pFormat, void* pArgs) = 0;
};
extern Logger_00000001412B6410* g_0000000141EBC5B8;   // 0x0000000141EBC5B8

// 0x00000001412B6410
void sub_00000001412B6410(unsigned int nArg, void* pFormat, void* pArgs)
{

	g_0000000141EBC5B8->Write(0x5869BE8C, 5, nArg, pFormat, pArgs);
}
