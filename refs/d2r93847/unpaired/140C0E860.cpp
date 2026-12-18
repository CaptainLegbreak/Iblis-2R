// When 0x140A74350 accepts the object, applies 0x140A956D0's value to it through 0x140C087D0. Written from the
// disassembly.

unsigned char sub_0000000140A74350(void* pObject);   // 0x0000000140A74350
int sub_0000000140A956D0();   // 0x0000000140A956D0
void sub_0000000140C087D0(void* pObject, int nValue);   // 0x0000000140C087D0

// 0x0000000140C0E860
bool sub_0000000140C0E860(void* pObject)
{
    if (!sub_0000000140A74350(pObject))
        return false;
    sub_0000000140C087D0(pObject, sub_0000000140A956D0());
    return true;
}
