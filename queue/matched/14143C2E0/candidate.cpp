struct Stream_14143C2E0
{
	virtual void Slot00();
	virtual void Slot08();
	virtual void Slot10();
	virtual void Slot18();
	virtual void Slot20();
	virtual void Slot28();
	virtual void Slot30();
	virtual void Slot38();
	virtual int GetState();
};

struct Reader_14143C2E0
{
	void* p00;
	Stream_14143C2E0* pStream;   // +0x08
	char pad10[0xA8 - 0x10];
	long long nConsumed;         // +0xA8

	void sub_000000014143C730();   // 0x000000014143C730
	void Consume(long long nBytes);
};

// 0x000000014143C2E0
void Reader_14143C2E0::Consume(long long nBytes)
{
	nConsumed += nBytes;
	if (pStream->GetState() == 1)
	{
		sub_000000014143C730();
	}
}
