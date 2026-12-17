// Byte-wise string compare (strcmp semantics on unsigned chars). Written from the disassembly.

// 0x00000001412277A0
int sub_00000001412277A0(const unsigned char* szFirst, const unsigned char* szSecond)
{
    int nFirst = *szFirst++;
    int nSecond = *szSecond++;
    while (nFirst && nFirst == nSecond)
    {
        nFirst = *szFirst++;
        nSecond = *szSecond++;
    }

    return nFirst - nSecond;
}
