struct D2Object140AC9300Strc
{
    char pad0x00[0x128];
    void* p128;                         // 0x128
    void* p130;                         // 0x130
};

// 0x0000000140AC9300
void sub_0000000140AC9300(D2Object140AC9300Strc* pObject, void* p1, void* p2, int* pCount)
{
    if (*pCount <= 0)
    {
        pObject->p128 = p1;
        pObject->p130 = p2;
    }
}
