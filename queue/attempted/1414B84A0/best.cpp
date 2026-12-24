extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

// Resets a state block: clears its body and its header word.

struct State
{
    int nHeader;
    unsigned char aBody[0x90];
};

// 0x00000001414B84A0
void sub_00000001414B84A0(State* pState)
{
    if (pState)
    {
        memset(pState->aBody, 0, sizeof(pState->aBody));
        pState->nHeader = 0;
    }
}
