void sub_0000000140942320(char* pThis, void* p2, void* p3, void* p4);   // 0x0000000140942320
struct State_0000000140E657A0;
void sub_0000000140E657A0(State_0000000140E657A0* pState);   // 0x0000000140E657A0

// 0x00000001408C5550
void sub_00000001408C5550(char* pThis, void* p2, void* p3, void* p4)
{
    sub_0000000140942320(pThis + 8, p2, p3, p4);
    sub_0000000140E657A0((State_0000000140E657A0*)(pThis + 0x610));
}
