// At exit: destroys the 5 elements (0x268 bytes each) of the global array that ends at 0x0000000141D61248, last first.
struct Element_1407EE8C0
{
    char unk0x000[0x268];
    ~Element_1407EE8C0();   // 0x00000001407E4300
};
extern void* g_0000000141D61248;     // 0x0000000141D61248

// 0x000000014152E060
void sub_000000014152E060()
{
    unsigned long long n = 5;
    Element_1407EE8C0* pElement = (Element_1407EE8C0*)&g_0000000141D61248;   // one past the last element
    do
    {
        --pElement;
        pElement->~Element_1407EE8C0();
    } while (--n);
}
