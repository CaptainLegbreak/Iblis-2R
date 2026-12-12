struct Key_140B22570
{
	void* pFirst;    // +0x00
	void* pSecond;   // +0x08

	Key_140B22570(const Key_140B22570& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond) {}
};

struct Result_140B22570
{
	void* pFirst;    // +0x00
	void* pSecond;   // +0x08
};

struct Service_140B22570
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual Result_140B22570 Find(Key_140B22570 tKey);
};

struct Owner_140B22570
{
	char pad00[0x88];
	Service_140B22570* pService;   // +0x88

	Result_140B22570 Find(Key_140B22570 tKey);
};

// 0x0000000140B22570
Result_140B22570 Owner_140B22570::Find(Key_140B22570 tKey)
{
	return pService->Find(tKey);
}
