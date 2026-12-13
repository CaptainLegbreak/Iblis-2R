struct Child_1406B6200
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Refresh();
	char unk0x08[0x50 - 0x08];
	bool bActive;   // 0x50
};

struct Object_1406B6200
{
	char unk0x00[0x50];
	bool bActive;                   // 0x50
	char unk0x51[0x58 - 0x51];
	Child_1406B6200** ppChildren;   // 0x58
	unsigned long long nChildren;   // 0x60
	char unk0x68[0x5B5 - 0x68];
	bool bPressPending;             // 0x5B5
};

// Placeholder for the unnamed import slot 0x1415DCE88 (GetKeyState or GetAsyncKeyState: not settled).
extern "C" __declspec(dllimport) short KeyState_1406B6200(int nKey);

// 0x00000001406B6200
void sub_00000001406B6200(Object_1406B6200* pThis)
{
	if (pThis->bPressPending && !(KeyState_1406B6200(1) & 0x8000))
		pThis->bPressPending = false;
	if (pThis->bActive)
	{
		for (Child_1406B6200** ppChild = pThis->ppChildren, **ppEnd = ppChild + pThis->nChildren; ppChild != ppEnd; ++ppChild)
			if ((*ppChild)->bActive)
				(*ppChild)->Refresh();
	}
}
