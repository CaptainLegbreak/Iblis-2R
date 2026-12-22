#include <string.h>
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Buffer_1407ED9C0
{
    unsigned int* pData;                    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407EA3C0(Buffer_1407ED9C0* pThis, unsigned int nCapacity);   // 0x00000001407EA3C0

struct View_140F7C390
{
    void* pData;
    unsigned int nCount;
};

struct Grid_140F7C390;
void sub_0000000140F7CAA0(Grid_140F7C390* pThis, View_140F7C390 tFirst, View_140F7C390 tSecond, View_140F7C390 tCells);   // 0x0000000140F7CAA0
void sub_0000000140F7C670(void* pObject);   // 0x0000000140F7C670

struct Grid_140F7C390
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

// 0x0000000140F7C390
bool Grid_140F7C390::Rebuild()
{
    Buffer_1407ED9C0 tCells = {};
    if (nMode < 2)
    {
        if (!n1A0)
        {
            sub_0000000140F7C670(this);
            return true;
        }
    }
    else
    {
        if (nMode != 2)
        {
            sub_0000000140F7C670(this);
            return true;
        }
        unsigned int nWanted = n190 * 2;
        unsigned int nHave = n1A0;
        if (nHave == nWanted)
        {
            sub_0000000140F7C670(this);
            return true;
        }
        if (!nWanted || sub_00000001407EA3C0(&tCells, nWanted))
            tCells.nSize = nWanted;
        if (nHave < nWanted)
            memset(&tCells.pData[nHave], 0, (unsigned long long)(nWanted - nHave) * 4);
    }
    View_140F7C390 tFirst = { p178, n180 };
    View_140F7C390 tSecond = { p188, n190 };
    View_140F7C390 tView = { tCells.pData, tCells.nSize };
    sub_0000000140F7CAA0(this, tFirst, tSecond, tView);
    if (tCells.pData)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(tCells.pData, 0);
        else
            sub_00000001407E3030(tCells.pData, 0);
    }
    sub_0000000140F7C670(this);
    return true;
}
