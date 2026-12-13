// At exit: destroys the 5 elements (0x268 bytes each) of the global array that ends at 0x0000000141E504F8, last first.
struct Element_14085FB10
{
    char unk0x000[0x268];
    ~Element_14085FB10();   // 0x00000001408554B0
};
extern void* g_0000000141E504F8;     // 0x0000000141E504F8

// 0x00000001415BC800
void sub_00000001415BC800()
{
    unsigned long long n = 5;
    Element_14085FB10* pElement = (Element_14085FB10*)&g_0000000141E504F8;   // one past the last element
    do
    {
        --pElement;
        pElement->~Element_14085FB10();
    } while (--n);
}
