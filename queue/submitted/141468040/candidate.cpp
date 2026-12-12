struct Counter_141468040;

struct CounterVtbl_141468040
{
	void* pSlot00;
	unsigned long long (*pCount)(Counter_141468040* pThis, void* pKey);
};

struct Counter_141468040
{
	CounterVtbl_141468040* pVtbl;
};

struct Source_141468040
{
	virtual void Slot00();
	virtual void Slot08();
	virtual void Slot10();
	virtual void Slot18();
	virtual void* GetKey();
};

struct Table_141468040 : Source_141468040
{
	Counter_141468040* pCounter;   // +0x08

	unsigned long long GetByteSize();
};

// 0x0000000141468040
unsigned long long Table_141468040::GetByteSize()
{
	Counter_141468040* pTableCounter = pCounter;
	unsigned long long (*pCount)(Counter_141468040*, void*) = pTableCounter->pVtbl->pCount;
	return pCount(pTableCounter, GetKey()) * 8;
}
