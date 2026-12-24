// Runtime helper that calls a funclet with its frame set (attempt in C; the runtime's own version).

void* sub_00000001414E6D20(void* pFunclet, void* pFrame);   // 0x00000001414E6D20
void sub_00000001414E6D50();   // 0x00000001414E6D50

// 0x00000001414E6C60
void sub_00000001414E6C60(void* pFunclet, void** ppFrame, int nState)
{
    reinterpret_cast<void (*)()>(sub_00000001414E6D20(pFunclet, *ppFrame))();
    sub_00000001414E6D50();
}
