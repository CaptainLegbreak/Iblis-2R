// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
struct Record_140CB0870;
Record_140CB0870* sub_0000000140940200(Record_140CB0870* pDst, const Record_140CB0870* pSrc);   // 0x0000000140CB0870
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B03D0[];   // 0x00000001416B03D0

// 0x0000000140CB08F0
void** sub_0000000140CB08F0(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    sub_0000000140940200((Record_140CB0870*)&pWhere[1], (const Record_140CB0870*)&pThis[1]);
    pWhere[0] = g_00000001416B03D0;
    return pWhere;
}
