struct State_14051CAB0;
struct Shared_14051CAB0;
void sub_000000014051CAB0(State_14051CAB0* pThis, const Shared_14051CAB0* pShared, int nEvent);   // 0x000000014051CAB0

// 0x0000000140557640
void sub_0000000140557640(char* pThis, void* pArg, int* pValue)
{
    sub_000000014051CAB0((State_14051CAB0*)(pThis + 8), (const Shared_14051CAB0*)pArg, *pValue);
}
