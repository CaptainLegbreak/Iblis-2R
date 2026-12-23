struct Hook_140A19620;
struct Target_140A19620;
void sub_0000000140A19620(Hook_140A19620* pHook, Target_140A19620*** pppTarget);   // 0x0000000140A19620

// 0x0000000140A5DE60
void sub_0000000140A5DE60(char* pThis, char* p2)
{
    sub_0000000140A19620((Hook_140A19620*)(*(void**)(*(char**)(pThis + 0x30) + 0x20)), (Target_140A19620***)(p2 + 8));
}
