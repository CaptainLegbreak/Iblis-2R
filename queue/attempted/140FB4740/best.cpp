// A this-adjusting forwarder: the object's base sits 0x18 into the derived object.
void sub_0000000140FB3760(char* pThis);   // 0x0000000140FB3760

// 0x0000000140FB4740
void sub_0000000140FB4740(char* pThis)
{
    sub_0000000140FB3760(pThis - 0x18);
}
