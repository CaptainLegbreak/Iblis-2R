struct Handle_1404D6450;
void sub_00000001404D6450(void* pUnused, const Handle_1404D6450& tResource, int nState);   // 0x00000001404D6450

// Forwards to 0x1404D6450 with the value argument 3 points to.
// 0x00000001404DA7D0
void sub_00000001404DA7D0(void* pArg0, void* pArg1, const int* pValue)
{
    sub_00000001404D6450(pArg0, *(const Handle_1404D6450*)pArg1, *pValue);
}
