struct Entry_1401AC920
{
	void* pOwner;   // +0x00
	int nValue;     // +0x08
	int nExtra;     // +0x0C
};

struct Source_1401AC920
{
	Entry_1401AC920 GetRect();   // 0x00000001405F8000
};

struct Widget_1401AC920
{
	char pad00[0x30];
	Source_1401AC920* pSource;   // +0x30
	char pad38[0x1A];
	bool bUseSource;             // +0x52
	char pad53[0x1D];
	Entry_1401AC920 tEntry;        // +0x70
};

// 0x00000001401AC920
int sub_00000001401AC920(Widget_1401AC920* pWidget)
{
	if (pWidget->bUseSource)
	{
		Entry_1401AC920 tEntry = pWidget->pSource->GetRect();
		return tEntry.nValue;
	}
	Entry_1401AC920 tEntry = pWidget->tEntry;
	return tEntry.nValue;
}
