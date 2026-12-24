extern "C" __declspec(dllimport) unsigned int __stdcall MapVirtualKeyA(unsigned int uCode, unsigned int uMapType);
extern unsigned char g_0000000141E3F428[];   // 0x0000000141E3F428
void sub_0000000140B3B830(void* pTarget, int nFirst, const void* pKey, int nThird, void* pFourth);   // 0x0000000140B3B830

struct Key_140B3CB80
{
    unsigned int nPacked;       // 0x00
    int n04;                    // 0x04
    unsigned int nChar;         // 0x08
    int n0C;                    // 0x0C
    unsigned long long lParam;  // 0x10
};

// Passes on a typed character unless its key is marked as handled.
// 0x0000000140B3CB80
void sub_0000000140B3CB80(void* pTarget, unsigned long long nChar, long long lParam, bool bUp)
{
    unsigned int nKey = MapVirtualKeyA((unsigned char)(lParam >> 16), 1);
    if (g_0000000141E3F428[nKey >> 3] & (1 << (nKey & 7)))
        return;
    Key_140B3CB80 tKey;
    unsigned short nFlags = (unsigned short)((unsigned long long)lParam >> 16) & 0x4000 | bUp << 15;
    tKey.nPacked = nFlags << 16 | (nChar & 0x3FFFFFFF);
    tKey.n04 = 0;
    tKey.nChar = (unsigned int)nChar;
    tKey.n0C = 0;
    tKey.lParam = lParam;
    sub_0000000140B3B830(pTarget, 2, &tKey, 0, nullptr);
}
