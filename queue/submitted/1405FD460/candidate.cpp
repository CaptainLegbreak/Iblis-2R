struct Obj1405FD460
{
    void* p0;
    void (*pfn8)(void* p1, void* p2, unsigned char n3);
    unsigned char n10;
    char pad11[7];
    void* p18;
};

// 0x00000001405FD460
void sub_00000001405FD460(Obj1405FD460* pThis, void* p2)
{
    pThis->pfn8(pThis->p18, p2, pThis->n10);
}
