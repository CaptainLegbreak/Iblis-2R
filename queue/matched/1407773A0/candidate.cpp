typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
extern void* g_0000000141CF8E20;   // 0x0000000141CF8E20
void sub_0000000140777400(void* pObject);   // 0x0000000140777400
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

// 0x00000001407773A0
void sub_00000001407773A0()
{
	void* pObject = g_0000000141CF8E20;
	if (pObject)
	{
		sub_0000000140777400(pObject);
		if (g_0000000141CF8068)
		{
			g_0000000141CF8068(pObject, 0);
		}
		else
		{
			sub_0000000140771F10(pObject, 0);
		}
	}
	g_0000000141CF8E20 = nullptr;
}
