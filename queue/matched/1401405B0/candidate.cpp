struct Obj1401405B0
{
    char pad0[0x10];
    bool b10;
    char pad11[7];
    void* p18;
};

// 0x00000001401405B0
Obj1401405B0* sub_00000001401405B0(Obj1401405B0* pThis)
{
    pThis->b10 = false;
    pThis->p18 = nullptr;
    return pThis;
}
