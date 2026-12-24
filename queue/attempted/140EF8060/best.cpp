#include <string.h>
typedef void (*Free_000000014077B350)(void* pMemory, int nFlags);
extern Free_000000014077B350 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Buffer_14077C8A0
{
    unsigned int* pData;                    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407792A0(Buffer_14077C8A0* pThis, unsigned int nCapacity);   // 0x00000001407792A0

struct View_140EF8060
{
    void* pData;
    unsigned int nCount;
};

struct Grid_140EF8060;
void sub_0000000140EF8770(Grid_140EF8060* pThis, View_140EF8060 tFirst, View_140EF8060 tSecond, View_140EF8060 tCells);   // 0x0000000140EF8770
void sub_0000000140EF8340(void* pObject);   // 0x0000000140EF8340

struct Grid_140EF8060
{
    char pad000[0x170];
    unsigned int nMode;                     // 0x170
    char pad174[4];
    void* p178;                             // 0x178
    unsigned int n180;                      // 0x180
    char pad184[4];
    void* p188;                             // 0x188
    unsigned int n190;                      // 0x190
    char pad194[0x1A0 - 0x194];
    unsigned int n1A0;                      // 0x1A0
    bool Rebuild();
};

// 0x0000000140EF8060
bool Grid_140EF8060::Rebuild()
{
    Buffer_14077C8A0 tCells = {};
    if (nMode < 2)
    {
        if (!n1A0)
        {
            sub_0000000140EF8340(this);
            return true;
        }
    }
    else
    {
        if (nMode != 2)
        {
            sub_0000000140EF8340(this);
            return true;
        }
        unsigned int nWanted = n190 * 2;
        unsigned int nHave = n1A0;
        if (nHave == nWanted)
        {
            sub_0000000140EF8340(this);
            return true;
        }
        if (!nWanted || sub_00000001407792A0(&tCells, nWanted))
            tCells.nSize = nWanted;
        if (nHave < nWanted)
            memset(&tCells.pData[nHave], 0, (unsigned long long)(nWanted - nHave) * 4);
    }
    View_140EF8060 tFirst = { p178, n180 };
    View_140EF8060 tSecond = { p188, n190 };
    View_140EF8060 tView = { tCells.pData, tCells.nSize };
    sub_0000000140EF8770(this, tFirst, tSecond, tView);
    if (tCells.pData)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(tCells.pData, 0);
        else
            sub_0000000140771F10(tCells.pData, 0);
    }
    sub_0000000140EF8340(this);
    return true;
}
