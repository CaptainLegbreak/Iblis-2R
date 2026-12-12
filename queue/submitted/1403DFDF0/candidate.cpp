struct Rect_1403DFDF0
{
	char pad00[0x0C];
	int nX;        // +0x0C
	int nY;        // +0x10
	int nLayer;    // +0x14
};

void sub_00000001403DDEF0(void* pTarget, int nId, int nX, int nY, int nLayer);   // 0x00000001403DDEF0

struct Callback_1403DFDF0
{
	void* p00;
	int* pId;               // +0x08
	Rect_1403DFDF0* pRect;  // +0x10

	void Invoke(void** ppTarget);
};

// 0x00000001403DFDF0
void Callback_1403DFDF0::Invoke(void** ppTarget)
{
	sub_00000001403DDEF0(*ppTarget, *pId, pRect->nX, pRect->nY, pRect->nLayer);
}
