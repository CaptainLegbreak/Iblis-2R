// Writes the character 0x69 into the buffer when 0x140CBA1B0 succeeds on it.

int sub_0000000140CBA1B0(char* pBuffer);   // 0x0000000140CBA1B0

// 0x00000001416D3710
void sub_00000001416D3710(char* pBuffer)
{
    if (sub_0000000140CBA1B0(pBuffer))
    {
        *pBuffer = 0x69;
    }
}
