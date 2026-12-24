struct Counter_1413D9A00;

struct CounterVtbl_1413D9A00
{
	void* pSlot00;
	unsigned long long (*pCount)(Counter_1413D9A00* pThis, void* pKey);
};

struct Counter_1413D9A00
{
	CounterVtbl_1413D9A00* pVtbl;
};

struct Source_1413D9A00
{
	virtual void Slot00();
	virtual void Slot08();
	virtual void Slot10();
	virtual void Slot18();
	virtual void* GetKey();
};

struct Table_1413D9A00 : Source_1413D9A00
{
	Counter_1413D9A00* pCounter;   // +0x08

	unsigned long long GetByteSize();
};

// 0x00000001413D9A00
unsigned long long Table_1413D9A00::GetByteSize()
{
	Counter_1413D9A00* pTableCounter = pCounter;
	unsigned long long (*pCount)(Counter_1413D9A00*, void*) = pTableCounter->pVtbl->pCount;
	return pCount(pTableCounter, GetKey()) * 8;
}
