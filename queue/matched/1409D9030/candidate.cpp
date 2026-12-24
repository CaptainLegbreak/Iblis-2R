struct Unit_A4BD20
{
    char pad0[0x90];
    void* p90;
};

struct Writer_1409E4E60;
struct Source_1409E4E60;
struct Item_1409E4E60;
void Dispatch(Writer_1409E4E60* pWriter, const Source_1409E4E60* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_1409E4E60* const* ppItems);   // 0x00000001409E4E60

// 0x00000001409D9030
void sub_00000001409D9030(Unit_A4BD20* pThis, int a, int b, int c, int d, void* e)
{
    Dispatch((Writer_1409E4E60*)pThis, (const Source_1409E4E60*)pThis->p90, a, b, c, d, (const Item_1409E4E60*const*)e);
}
