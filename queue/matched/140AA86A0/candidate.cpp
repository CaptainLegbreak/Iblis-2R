struct Key_140AA86A0
{
	void* pFirst;    // +0x00
	void* pSecond;   // +0x08

	Key_140AA86A0(const Key_140AA86A0& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond) {}
};

struct Result_140AA86A0
{
	void* pFirst;    // +0x00
	void* pSecond;   // +0x08
};

struct Service_140AA86A0
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual Result_140AA86A0 Find(Key_140AA86A0 tKey);
};

struct Owner_140AA86A0
{
	char pad00[0x88];
	Service_140AA86A0* pService;   // +0x88

	Result_140AA86A0 Find(Key_140AA86A0 tKey);
};

// 0x0000000140AA86A0
Result_140AA86A0 Owner_140AA86A0::Find(Key_140AA86A0 tKey)
{
	return pService->Find(tKey);
}
