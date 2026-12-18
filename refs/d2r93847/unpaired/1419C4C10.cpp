// Forwarder: calls 0x1419C7790 with a null first argument, then the object and the four doubles. Written from the
// disassembly.

void sub_00000001419C7790(void* pContext, void* pObject, double dFirst, double dSecond, double dThird, double dFourth);   // 0x00000001419C7790

// 0x00000001419C4C10
void sub_00000001419C4C10(void* pObject, double dFirst, double dSecond, double dThird, double dFourth)
{
    sub_00000001419C7790(nullptr, pObject, dFirst, dSecond, dThird, dFourth);
}
