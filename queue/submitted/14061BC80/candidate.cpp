#include <stdlib.h>
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct Range_140613270
{
    void* pBegin;
    void* pEnd;

    Range_140613270(const Range_140613270& tOther) : pBegin(tOther.pBegin), pEnd(tOther.pEnd) {}
};
struct Text_140479150;
unsigned long long sub_0000000140479150(const Text_140479150* pText);   // 0x0000000140479150

struct OptionalInt_14061BC80
{
    int nValue;                             // 0x00
    bool bSet;                              // 0x04
    int GetValueOr(const int& nOther) const { return bSet ? nValue : nOther; }
};
struct Edit_14061BED0
{
    char pad0000[0x558];
    Range_140613270 tText;                 // 0x0558
    char pad0568[0x18];
    unsigned long long nImage;              // 0x0580
    char pad0588[0xD44];
    int nStart;                             // 0x12CC
    int nStep;                              // 0x12D0
    int nFastStep;                          // 0x12D4
    int nFastDelay;                         // 0x12D8
    int nFastestStep;                       // 0x12DC
    int nFastestDelay;                      // 0x12E0
    OptionalInt_14061BC80 tValue;           // 0x12E4
    int nChange;                            // 0x12EC
    char pad12F0[8];
    unsigned long long nPressed;            // 0x12F8
};
void sub_000000014061BE10(Edit_14061BED0* pEdit, int nValue);   // 0x000000014061BE10

__forceinline unsigned long long GetNanoseconds()
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    unsigned long long nCount = li.QuadPart;
    unsigned long long nFrequency = g_0000000141C2D860();
    unsigned long long nWhole = nCount / nFrequency;
    unsigned long long nPart = nCount % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
__forceinline long long GetMillisecondsSince(const unsigned long long& nStart) { return static_cast<long long>(GetNanoseconds() - nStart) / 1000000; }

// Moves a number field on while its button stays down; after a while it goes in larger steps.
// 0x000000014061BC80
void sub_000000014061BC80(Edit_14061BED0* pEdit)
{
    sub_000000014061BE10(pEdit, pEdit->tValue.GetValueOr(pEdit->nStart) + pEdit->nChange);
    if (GetMillisecondsSince(pEdit->nPressed) >= pEdit->nFastDelay && abs(pEdit->nChange) == pEdit->nStep)
    {
        if (pEdit->nChange < 0)
            pEdit->nChange = -pEdit->nFastStep;
        else
            pEdit->nChange = pEdit->nFastStep;
    }
    if (GetMillisecondsSince(pEdit->nPressed) >= pEdit->nFastestDelay && abs(pEdit->nChange) == pEdit->nFastStep)
    {
        if (pEdit->nChange < 0)
            pEdit->nChange = -pEdit->nFastestStep;
        else
            pEdit->nChange = pEdit->nFastestStep;
    }
    Range_140613270 tImage = pEdit->tText;
    pEdit->nImage = sub_0000000140479150(reinterpret_cast<const Text_140479150*>(&tImage));
}
