struct Hook_1409A6A10;
struct Target_1409A6A10;
void sub_00000001409A6A10(Hook_1409A6A10* pHook, Target_1409A6A10*** pppTarget);   // 0x00000001409A6A10

// 0x00000001409D1020
void sub_00000001409D1020(char* pThis, char* p2)
{
    sub_00000001409A6A10((Hook_1409A6A10*)(*(void**)(*(char**)(pThis + 0x20) + 0x28)), (Target_1409A6A10***)(p2 + 8));
}
