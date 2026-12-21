struct RECT_140065A60
{
    int left;
    int top;
    int right;
    int bottom;
};

struct Pair_140065A60
{
    int nLow;
    int nHigh;
};

union Local_140065A60
{
    RECT_140065A60 tRect;
    Pair_140065A60 tPair;
};

extern "C" __declspec(dllimport) int __stdcall GetClientRect(void* hWnd, RECT_140065A60* pRect);
extern void* g_0000000141EF6E20;   // 0x0000000141EF6E20
unsigned long long sub_00000001400659D0();   // 0x00000001400659D0

// 0x0000000140065A60
unsigned long long sub_0000000140065A60()
{
    Local_140065A60 tLocal;
    GetClientRect(g_0000000141EF6E20, &tLocal.tRect);
    int nWidth = tLocal.tRect.right - tLocal.tRect.left;
    int nHeight = tLocal.tRect.bottom - tLocal.tRect.top;
    unsigned long long nAspect = sub_00000001400659D0();
    tLocal.tPair.nLow = 0;
    tLocal.tPair.nHigh = 0;
    if (nWidth != 0 && nHeight != 0 && (int)(nAspect >> 32) != 0 && (int)nAspect != 0)
    {
        if (nWidth >= nHeight)
        {
            tLocal.tPair.nHigh = nHeight;
            tLocal.tPair.nLow = nHeight * (int)nAspect / (int)(nAspect >> 32);
        }
        else
        {
            tLocal.tPair.nLow = nWidth;
            tLocal.tPair.nHigh = (int)(nAspect >> 32) * nWidth / (int)nAspect;
        }
    }
    return *(unsigned long long*)&tLocal.tPair;
}
