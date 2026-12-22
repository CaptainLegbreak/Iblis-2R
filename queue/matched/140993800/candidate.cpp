#include <xmmintrin.h>
struct sub_0000000140993800_Inner
{
    void* pUnk00;
    void* pValue;                           // 0x08
};

struct sub_0000000140993800_Owner
{
    void* pUnk00;
    sub_0000000140993800_Inner* pInner;     // 0x08
};

struct sub_0000000140993800_Entry
{
    void* pValue;                           // 0x00
    char aUnk08[8];
    unsigned char nType;                    // 0x10
    unsigned char nState;                   // 0x11
    char aUnk12[0xE];
    float aValue[4];                        // 0x20
};

struct sub_0000000140993800_List
{
    unsigned int nCount;
    char aUnk04[0x2C];
    sub_0000000140993800_Entry aEntries[1]; // 0x30
};

void sub_0000000140980790(sub_0000000140993800_Inner* pInner, void* pContext, unsigned char nKind);   // 0x0000000140980790
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140993800
void sub_0000000140993800(sub_0000000140993800_Owner* pThis, void* pContext, sub_0000000140993800_List* pList)
{
    void* pValue = pThis->pInner->pValue;
    sub_0000000140993800_Entry* pEntry = &pList->aEntries[pList->nCount++];
    [&]() -> void
    {
        pEntry->pValue = pValue;
        pEntry->nType = 2;
        _mm_storeu_ps(pEntry->aValue, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
        pEntry->nState = pEntry->nState != 2 ? 1 : 3;
        sub_0000000140980790(pThis->pInner, pContext, 9);
    }();
}
