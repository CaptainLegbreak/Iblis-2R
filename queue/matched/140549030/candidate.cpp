struct Handle_140544CF0;
void sub_0000000140544CF0(void* pUnused, const Handle_140544CF0& tResource, int nState);   // 0x0000000140544CF0

// Forwards to 0x140544CF0 with the value argument 3 points to.
// 0x0000000140549030
void sub_0000000140549030(void* pArg0, void* pArg1, const int* pValue)
{
    sub_0000000140544CF0(pArg0, *(const Handle_140544CF0*)pArg1, *pValue);
}
