struct Stream_1413AD450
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

struct Reader_1413AD450
{
	void* p00;
	Stream_1413AD450* pStream;   // +0x08
	char pad10[0xA8 - 0x10];
	long long nConsumed;         // +0xA8

	void sub_00000001413AD8A0();   // 0x00000001413AD8A0
	void Consume(long long nBytes);
};

// 0x00000001413AD450
void Reader_1413AD450::Consume(long long nBytes)
{
	nConsumed += nBytes;
	if (pStream->GetState() == 1)
	{
		sub_00000001413AD8A0();
	}
}
