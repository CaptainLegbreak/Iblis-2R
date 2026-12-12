// Runtime helper that calls a funclet with its frame set (attempt in C; the runtime's own version).

void* sub_0000000141575360(void* pFunclet, void* pFrame);   // 0x0000000141575360
void sub_0000000141575390();   // 0x0000000141575390

// 0x00000001415752A0
void sub_00000001415752A0(void* pFunclet, void** ppFrame, int nState)
{
    reinterpret_cast<void (*)()>(sub_0000000141575360(pFunclet, *ppFrame))();
    sub_0000000141575390();
}
