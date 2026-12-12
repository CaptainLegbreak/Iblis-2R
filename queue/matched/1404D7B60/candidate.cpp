void sub_00000001404D7440(char* pThis);   // 0x00000001404D7440
// iblis: differs this tail call passes its own first argument through rcx unchanged, so the callee takes it

// 0x00000001404D7B60
void sub_00000001404D7B60(char* pThis)
{
    if (pThis[0x24B4])
        sub_00000001404D7440(pThis);
}
