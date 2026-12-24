struct State_1407D5C90;
struct Shared_1407D5C90;
void sub_00000001407D5C90(State_1407D5C90* pThis, const Shared_1407D5C90* pShared, int nEvent);   // 0x00000001407D5C90

// 0x00000001407D6BA0
void sub_00000001407D6BA0(char* p1, void* p2, int* p3)
{
    sub_00000001407D5C90((State_1407D5C90*)(p1 + 0x8), (const Shared_1407D5C90*)p2, *p3);
}
