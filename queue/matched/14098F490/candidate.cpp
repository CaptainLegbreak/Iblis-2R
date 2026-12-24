struct PSH_GlobalsRec_
{
	char pad0[0xCC];
	int nX;            // 0xCC
	int nY;            // 0xD0
	char pad1[0x198 - 0xD4];
	int nWidth;        // 0x198
	int nHeight;       // 0x19C
	char tSize[0x10];  // 0x1A0
};

struct PSH_GlobalsRec_;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef unsigned int FT_UInt;
void sub_000000014098EB30(PSH_Globals globals, FT_UInt direction);   // 0x000000014098EB30
void sub_000000014098EEC0(void* pSize, int nWidth, int nHeight);   // 0x000000014098EEC0

// 0x000000014098F490
void sub_000000014098F490(PSH_GlobalsRec_* pThis, int nX, int nWidth, int nY, int nHeight)
{
	if (nX != pThis->nX || nY != pThis->nY)
	{
		pThis->nX = nX;
		pThis->nY = nY;
		sub_000000014098EB30(pThis, 0);
	}
	if (nWidth != pThis->nWidth || nHeight != pThis->nHeight)
	{
		pThis->nWidth = nWidth;
		pThis->nHeight = nHeight;
		sub_000000014098EB30(pThis, 1);
		sub_000000014098EEC0(pThis->tSize, nWidth, nHeight);
	}
}
