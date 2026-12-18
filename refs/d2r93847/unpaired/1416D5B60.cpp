// Writes the character 0x6E into the buffer when 0x140CBB740 succeeds on it.

int sub_0000000140CBB740(char* pBuffer);   // 0x0000000140CBB740

// 0x00000001416D5B60
void sub_00000001416D5B60(char* pBuffer)
{
    if (sub_0000000140CBB740(pBuffer))
    {
        *pBuffer = 0x6E;
    }
}
