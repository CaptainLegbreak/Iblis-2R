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
void sub_0000000140A01740(PSH_Globals globals, FT_UInt direction);   // 0x0000000140A01740
void sub_0000000140A01AD0(void* pSize, int nWidth, int nHeight);   // 0x0000000140A01AD0

// 0x0000000140A020A0
void sub_0000000140A020A0(PSH_GlobalsRec_* pThis, int nX, int nWidth, int nY, int nHeight)
{
	if (nX != pThis->nX || nY != pThis->nY)
	{
		pThis->nX = nX;
		pThis->nY = nY;
		sub_0000000140A01740(pThis, 0);
	}
	if (nWidth != pThis->nWidth || nHeight != pThis->nHeight)
	{
		pThis->nWidth = nWidth;
		pThis->nHeight = nHeight;
		sub_0000000140A01740(pThis, 1);
		sub_0000000140A01AD0(pThis->tSize, nWidth, nHeight);
	}
}
