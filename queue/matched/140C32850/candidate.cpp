struct Manager;
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C30760(void* pObject);   // 0x0000000140C30760

struct State_0000000140C32850
{
    char pad0[8];
    int nState;
    char padC[0x28 - 0xC];
    int nCount;
    void* pFirst;
    void* pSecond;
};

// 0x0000000140C32850
void sub_0000000140C32850(State_0000000140C32850* pState)
{
    sub_0000000140C30760((char*)((Manager*)sub_0000000140C062C0()) + 0x5085A0);
    pState->nState = 2;
    pState->pFirst = nullptr;
    pState->nCount = 0;
    pState->pSecond = nullptr;
}
