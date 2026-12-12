struct Obj14083E210
{
    void* p0;
    void (*pfn8)(void* p1, void* p2);
};

// 0x000000014083E210
void sub_000000014083E210(Obj14083E210* pThis, void** ppArg, void* p3)
{
    pThis->pfn8(*ppArg, p3);
}
