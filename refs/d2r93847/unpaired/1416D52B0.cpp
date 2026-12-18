// Writes the character 0x6D into the buffer when 0x140CBB130 succeeds on it.

int sub_0000000140CBB130(char* pBuffer);   // 0x0000000140CBB130

// 0x00000001416D52B0
void sub_00000001416D52B0(char* pBuffer)
{
    if (sub_0000000140CBB130(pBuffer))
    {
        *pBuffer = 0x6D;
    }
}
