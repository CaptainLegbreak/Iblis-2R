struct Obj14058E620
{
    void* p0;
    void (*pfn8)(void* p1, void* p2, unsigned char n3);
    unsigned char n10;
    char pad11[7];
    void* p18;
};

// 0x000000014058E620
void sub_000000014058E620(Obj14058E620* pThis, void* p2)
{
    pThis->pfn8(pThis->p18, p2, pThis->n10);
}
