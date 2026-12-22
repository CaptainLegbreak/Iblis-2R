// iblis: eh:sc
#include "D2R/Allocator.h"
IAllocator* D2_GetAllocator();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    ~String_140035890() { if (!(nCapacity & 0x8000000000000000ull)) { char* pText = pData; D2_GetAllocator()->Free(pText); } }
};

struct TextView_140CC9460
{
    const char* pText;
    unsigned long long nLength;
};

struct Source_140CC9460
{
    char pad000[0x7A0];
    TextView_140CC9460 tDefault;            // 0x7A0
    char pad7B0[0x90E - 0x7B0];
    bool bHasAlternate;                     // 0x90E
    bool bUseAlternate;                     // 0x90F
    char pad910[0x918 - 0x910];
    TextView_140CC9460 tAlternate;          // 0x918
};

struct Control
{
    char pad000[0x57A];
    bool bChecked;                          // 0x57A
};
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050

struct Label_140D175F0;
void sub_0000000140D175F0(Label_140D175F0* pLabel, const String_140035890& tText);   // 0x0000000140D175F0

struct Object_140CC84C0
{
    char pad000[0x168];
    char tLabel[8];                         // 0x168
    void* p170;                             // 0x170
    Source_140CC9460* pSource;              // 0x178
    Control* pToggle;                       // 0x180
};
void sub_0000000140CC9010(Object_140CC84C0* pObject);   // 0x0000000140CC9010

// 0x0000000140CC9460
void sub_0000000140CC9460(Object_140CC84C0* pObject)
{
    Source_140CC9460* pSource = pObject->pSource;
    if (!pSource)
        return;
    {
        const TextView_140CC9460& tView = (pSource->bHasAlternate && pSource->bUseAlternate) ? pSource->tAlternate : pSource->tDefault;
        String_140035890 tText(tView.pText, tView.nLength);
        sub_0000000140D175F0((Label_140D175F0*)pObject->tLabel, tText);
    }
    sub_0000000140CC9010(pObject);
    Control* pToggle = pObject->pToggle;
    if (!pToggle)
        return;
    if (pObject->p170)
    {
        pToggle->bChecked = false;
        sub_000000014066E0F0(pToggle);
    }
    else
    {
        pToggle->bChecked = true;
        sub_000000014066E050(pToggle);
    }
}
