void sub_000000014048ACF0(char* pThis);   // 0x000000014048ACF0
// iblis: differs this tail call passes its own first argument through rcx unchanged, so the callee takes it

// 0x000000014048B410
void sub_000000014048B410(char* pThis)
{
    if (pThis[0x24B4])
        sub_000000014048ACF0(pThis);
}
