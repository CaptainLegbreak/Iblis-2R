struct State_140522B90;
struct Shared_140522B90;
void sub_0000000140522B90(State_140522B90* pThis, const Shared_140522B90* pShared, int nEvent);   // 0x0000000140522B90

// 0x00000001405574C0
void sub_00000001405574C0(char* pThis, void* pArg, int* pValue)
{
    sub_0000000140522B90((State_140522B90*)(pThis + 8), (const Shared_140522B90*)pArg, *pValue);
}
