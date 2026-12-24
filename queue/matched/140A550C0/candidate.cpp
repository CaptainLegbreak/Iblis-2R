struct Obj140A550C0
{
    void* p0;
    void* p8;
    bool b10;
};

void sub_0000000140A6B630(void* p1, void* p2, bool b3, bool b4);   // 0x0000000140A6B630

// 0x0000000140A550C0
void sub_0000000140A550C0(Obj140A550C0* pThis, void* p2)
{
    sub_0000000140A6B630(pThis->p8, p2, pThis->b10, false);
}
