extern "C" int __cdecl abs(int nValue);
#pragma intrinsic(abs)

struct Entry_140F7F8C0
{
    int nValue;                     // 0x00
    int n04;                        // 0x04
    int n08;                        // 0x08
};

struct Store_140F46D30
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};

extern int g_0000000141E75CBC;                  // 0x0000000141E75CBC
extern Entry_140F7F8C0 g_0000000141C37838[];    // 0x0000000141C37838
extern Store_140F46D30 g_0000000141FA2680;      // 0x0000000141FA2680

void sub_0000000140FB0F50(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000140FB0F50

// Same as its neighbours, with the size and the table picked by the current row's value (16 bytes a step).
// 0x0000000140FB1160
void sub_0000000140FB1160(void* pFirst, void* pSecond, void* pThird)
{
    unsigned int nAxis = abs(g_0000000141C37838[g_0000000141E75CBC].nValue);
    sub_0000000140FB0F50(pFirst, pSecond, pThird, (nAxis + 3) << 4, 1.0f, (char*)&g_0000000141FA2680 + ((unsigned long long)(nAxis - 1) << 4));
}
