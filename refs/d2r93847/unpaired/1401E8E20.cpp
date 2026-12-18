// Reads the "Always Run" setting and applies it through 0x14008DE60.

void sub_0000000140A07480(const char* szName, int* pValue);   // 0x0000000140A07480
void sub_000000014008DE60(int nValue);   // 0x000000014008DE60

// 0x00000001401E8E20
void sub_00000001401E8E20()
{
    int nValue = 0;
    sub_0000000140A07480("Always Run", &nValue);
    sub_000000014008DE60(nValue);
}
