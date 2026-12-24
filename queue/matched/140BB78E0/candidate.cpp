struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140BB5800(void* pObject);   // 0x0000000140BB5800

struct State_0000000140BB78E0
{
    char pad0[8];
    int nState;
    char padC[0x28 - 0xC];
    int nCount;
    void* pFirst;
    void* pSecond;
};

// 0x0000000140BB78E0
void sub_0000000140BB78E0(State_0000000140BB78E0* pState)
{
    sub_0000000140BB5800((char*)((Manager*)sub_0000000140B8B7B0()) + 0x5085A0);
    pState->nState = 2;
    pState->pFirst = nullptr;
    pState->nCount = 0;
    pState->pSecond = nullptr;
}
