extern "C" int __cdecl abs(int nValue);
#pragma intrinsic(abs)

struct Entry_141003B90
{
    int nValue;                     // 0x00
    int n04;                        // 0x04
    int n08;                        // 0x08
};

struct Store_140FCB000
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};

extern int g_0000000141F64F2C;                  // 0x0000000141F64F2C
extern Entry_141003B90 g_0000000141D26A58[];    // 0x0000000141D26A58
extern Store_140FCB000 g_0000000142091C90;      // 0x0000000142091C90

void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220

// Same as its neighbours, with the size and the table picked by the current row's value (16 bytes a step).
// 0x0000000141035430
void sub_0000000141035430(void* pFirst, void* pSecond, void* pThird)
{
    unsigned int nAxis = abs(g_0000000141D26A58[g_0000000141F64F2C].nValue);
    sub_0000000141035220(pFirst, pSecond, pThird, (nAxis + 3) << 4, 1.0f, (char*)&g_0000000142091C90 + ((unsigned long long)(nAxis - 1) << 4));
}
