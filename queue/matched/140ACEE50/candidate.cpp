struct Obj140ACEE50
{
    void* p0;
    void* p8;
    bool b10;
};

void sub_0000000140AE53C0(void* p1, void* p2, bool b3, bool b4);   // 0x0000000140AE53C0

// 0x0000000140ACEE50
void sub_0000000140ACEE50(Obj140ACEE50* pThis, void* p2)
{
    sub_0000000140AE53C0(pThis->p8, p2, pThis->b10, false);
}
