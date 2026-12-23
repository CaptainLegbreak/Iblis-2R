void sub_00000001412B21D0(unsigned int nChannel);   // 0x00000001412B21D0
void sub_00000001412B12A0(unsigned int nChannel);   // 0x00000001412B12A0
void sub_00000001412B15C0(int nId);   // 0x00000001412B15C0
void sub_00000001412B24A0(unsigned int nChannel);   // 0x00000001412B24A0

// 0x0000000141104CB0
void sub_0000000141104CB0(void* pThis, int nId)
{
    sub_00000001412B21D0(nId);
    sub_00000001412B12A0(nId);
    sub_00000001412B15C0(nId);
    sub_00000001412B24A0(nId);
}
