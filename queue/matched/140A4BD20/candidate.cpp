struct Unit_A4BD20
{
    char pad0[0x90];
    void* p90;
};

struct Writer_140A57B50;
struct Source_140A57B50;
struct Item_140A57B50;
void Dispatch(Writer_140A57B50* pWriter, const Source_140A57B50* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_140A57B50* const* ppItems);   // 0x0000000140A57B50

// 0x0000000140A4BD20
void sub_0000000140A4BD20(Unit_A4BD20* pThis, int a, int b, int c, int d, void* e)
{
    Dispatch((Writer_140A57B50*)pThis, (const Source_140A57B50*)pThis->p90, a, b, c, d, (const Item_140A57B50*const*)e);
}
