// iblis: std:c++17
struct sub_0000000140882D70_Self
{
    char _unk0x00[0xB88];
    bool bFlag;                                      // +0xB88
};

void sub_0000000140882DA0(sub_0000000140882D70_Self* pSelf, bool bValue);   // 0x0000000140882DA0
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)
void sub_00000001408700D0(sub_0000000140882D70_Self* pSelf);   // 0x00000001408700D0

// 0x0000000140882D70
void sub_0000000140882D70(sub_0000000140882D70_Self* pSelf)
{
    sub_0000000140882DA0(pSelf, !pSelf->bFlag);
    sub_00000001408700D0(pSelf);
}
