int sub_000000014008B2D0();   // 0x000000014008B2D0
void sub_00000001400A1930(int nPlayerId, unsigned char nValue, int nParam);   // 0x00000001400A1930

// 0x000000014012F730
void sub_000000014012F730(unsigned char* pPacket)
{
    unsigned char nValue = pPacket[1];
    sub_00000001400A1930(sub_000000014008B2D0(), nValue, -1);
}
