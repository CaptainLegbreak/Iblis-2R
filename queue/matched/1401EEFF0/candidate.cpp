struct Entry_1401EEFF0
{
	void* pOwner;   // +0x00
	int nValue;     // +0x08
	int nExtra;     // +0x0C
};

struct Source_1401EEFF0
{
	Entry_1401EEFF0 sub_0000000140667940();   // 0x0000000140667940
};

struct Widget_1401EEFF0
{
	char pad00[0x30];
	Source_1401EEFF0* pSource;   // +0x30
	char pad38[0x1A];
	bool bUseSource;             // +0x52
	char pad53[0x1D];
	Entry_1401EEFF0 tEntry;        // +0x70
};

// 0x00000001401EEFF0
int sub_00000001401EEFF0(Widget_1401EEFF0* pWidget)
{
	if (pWidget->bUseSource)
	{
		Entry_1401EEFF0 tEntry = pWidget->pSource->sub_0000000140667940();
		return tEntry.nValue;
	}
	Entry_1401EEFF0 tEntry = pWidget->tEntry;
	return tEntry.nValue;
}
