struct State_140591520;
struct Shared_140591520;
void sub_0000000140591520(State_140591520* pThis, const Shared_140591520* pShared, int nEvent);   // 0x0000000140591520

// 0x00000001405C6070
void sub_00000001405C6070(char* pThis, void* pArg, int* pValue)
{
    sub_0000000140591520((State_140591520*)(pThis + 8), (const Shared_140591520*)pArg, *pValue);
}
