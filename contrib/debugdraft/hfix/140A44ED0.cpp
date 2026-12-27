// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include "D2Assert.h"

// BC_VERIFY used as a condition: true when the expression is; the text is given beside it.
struct VerifySite
{
    const char* szFile;
    int nLine;
    const char* szMessage;
    const char* szTitle;
    const char* szExpression;
    unsigned char nKind;
};
#define BC_VERIFIED(expr, text) \
    ((expr) || ([](...) -> bool { \
        static VerifySite site = { __FILE__, __LINE__, "", "Verification Failed", "BC_VERIFY: " text, 2 }; \
        return D2_ReportAssert((D2AssertSite*)&site); }() && (__debugbreak(), 0)))

struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x9C];
    unsigned char nA4;                      // 0x9C
};

int UnitGetType(UNIT*);   // 0x00000001409F3CD0
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50
// iblis: differs the class name of a placeholder constructor is not the function's name

// 0x0000000140A44ED0
void sub_0000000140A44ED0(UNIT* pArg1, unsigned char nArg2)
{
    bool bIsValidAndCorrectType = pArg1 && UnitGetType(pArg1) == 4;
#line 1358 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    if (!BC_VERIFIED(bIsValidAndCorrectType, "bIsValidAndCorrectType"))
        return;
    ItemData* ptItemData = UnitGetItemData(pArg1);
#line 1364 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    if (!BC_VERIFIED(ptItemData, "ptItemData"))
        return;
    ptItemData->nA4 = nArg2;
}
