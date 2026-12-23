typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
extern void* g_0000000141DE8030;   // 0x0000000141DE8030
void sub_00000001407E8520(void* pObject);   // 0x00000001407E8520
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

// 0x00000001407E84C0
void sub_00000001407E84C0()
{
	void* pObject = g_0000000141DE8030;
	if (pObject)
	{
		sub_00000001407E8520(pObject);
		if (g_0000000141DE7278)
		{
			g_0000000141DE7278(pObject, 0);
		}
		else
		{
			sub_00000001407E3030(pObject, 0);
		}
	}
	g_0000000141DE8030 = nullptr;
}
