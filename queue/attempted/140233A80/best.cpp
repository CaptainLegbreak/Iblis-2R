struct Widget_140233A80
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Refresh();
	char unk0x08[0x51 - 0x08];
	bool visible;                    // 0x51
	char unk0x52[0x58 - 0x52];
	Widget_140233A80** ppChildren;   // 0x58
	unsigned long long nChildren;    // 0x60
};

extern void* g_0000000141EF6918;   // 0x0000000141EF6918
bool sub_00000001400A3BB0(void* pSettings, unsigned long long nHash);   // 0x00000001400A3BB0

// 0x0000000140233A80
void sub_0000000140233A80(Widget_140233A80* pThis)
{
	if (sub_00000001400A3BB0(g_0000000141EF6918, 0x58A6C9ACC4942E9Cull) && pThis->visible)
	{
		for (Widget_140233A80** ppChild = pThis->ppChildren, **ppEnd = ppChild + pThis->nChildren; ppChild != ppEnd; ++ppChild)
			if ((*ppChild)->visible)
				(*ppChild)->Refresh();
	}
}
