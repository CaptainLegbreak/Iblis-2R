struct State_14058B480;
struct Shared_14058B480;
void sub_000000014058B480(State_14058B480* pThis, const Shared_14058B480* pShared, int nEvent);   // 0x000000014058B480

// 0x00000001405C61F0
void sub_00000001405C61F0(char* pThis, void* pArg, int* pValue)
{
    sub_000000014058B480((State_14058B480*)(pThis + 8), (const Shared_14058B480*)pArg, *pValue);
}
