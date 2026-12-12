struct Listener_1415365D0
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Notify(void* const& pSource);
};

Listener_1415365D0** sub_0000000141536450();   // 0x0000000141536450

struct Handle_1415365D0
{
	void* pSource;   // +0x00
	int nState;      // +0x08

	void Release();
};

// 0x00000001415365D0
void Handle_1415365D0::Release()
{
	if (pSource && nState == 1)
	{
		(*sub_0000000141536450())->Notify(pSource);
	}
}
