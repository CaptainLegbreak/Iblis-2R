// iblis: std:c++17
#include <new>

struct Element_140595770
{
    char aData[0x18];
};

// blz array with room for four elements inline.
struct InlineArray_140595770
{
    Element_140595770* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    Element_140595770 aInline[4];               // 0x18

    InlineArray_140595770()
        : pData(aInline), nSize(0), nCapacity(4), bNotOwned(1)
    {
    }
};

struct Range_140595770
{
    InlineArray_140595770 tEntries;             // 0x00
    float fMin1 = 5.0f;                         // 0x78
    float fMax1 = 10.0f;                        // 0x7C
    float fMin2 = 5.0f;                         // 0x80
    float fMax2 = 10.0f;                        // 0x84
};

struct Flags_140595770
{
    bool bFlag = false;                         // 0x00
    int nValue = 0;                             // 0x04
    long long nUnknown;                         // 0x08
};

struct Settings_140595770
{
    Range_140595770 tRange0;                    // 0x000
    Range_140595770 tRange1;                    // 0x088
    Range_140595770 tRange2;                    // 0x110
    Range_140595770 tRange3;                    // 0x198
    int nValue220 = 0;                        // 0x220
    int nIndex = -1;                            // 0x224
    Flags_140595770 tFlags;                     // 0x228
    int nValue238 = 0;                          // 0x238
    int nValue23C = -1;                         // 0x23C
    int nValue240 = -1;                         // 0x240
    int nValue244 = 0;                          // 0x244
    void* pValue248 = nullptr;                  // 0x248
};

// Constructs the settings in place, value-initialised (the first argument is not used).
// 0x0000000140595770
void sub_0000000140595770(void* pUnused, Settings_140595770* pSettings)
{
    new (pSettings) Settings_140595770();
}
