// A stream buffer's bump: underflow, then return the next byte and advance the read pointer.
struct StreamBuffer_00000001403266C0
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual int Underflow();
	void* p08;                      // +0x08
	char* pNext;           // +0x10

	int Bump();
};

// 0x00000001403266C0
int StreamBuffer_00000001403266C0::Bump()
{
	if (Underflow() == -1)
	{
		return -1;
	}
	unsigned char nByte = (unsigned char)*pNext++;
	return nByte;
}
