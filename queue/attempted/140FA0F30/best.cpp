// A this-adjusting forwarder: the object's base sits 0x18 into the derived object.
void sub_0000000140F9FFC0(char* pThis);   // 0x0000000140F9FFC0

// 0x0000000140FA0F30
void sub_0000000140FA0F30(char* pThis)
{
    sub_0000000140F9FFC0(pThis - 0x18);
}
