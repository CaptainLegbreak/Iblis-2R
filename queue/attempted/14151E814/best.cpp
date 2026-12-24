struct D2FrameStrc { char pad0x00[0x48]; int* pValue; };
void sub_00000001414FEDCC(int n);   // 0x00000001414FEDCC

// 0x000000014151E814
void sub_000000014151E814(void* pUnused, D2FrameStrc* pFrame)
{
    sub_00000001414FEDCC(*pFrame->pValue);
}
