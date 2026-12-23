struct State_140846DD0;
struct Shared_140846DD0;
void sub_0000000140846DD0(State_140846DD0* pThis, const Shared_140846DD0* pShared, int nEvent);   // 0x0000000140846DD0

// 0x0000000140847CE0
void sub_0000000140847CE0(char* p1, void* p2, int* p3)
{
    sub_0000000140846DD0((State_140846DD0*)(p1 + 0x8), (const Shared_140846DD0*)p2, *p3);
}
