// Writes the character 0x6C into the buffer when 0x140CBAB50 succeeds on it.

int sub_0000000140CBAB50(char* pBuffer);   // 0x0000000140CBAB50

// 0x00000001416D4C50
void sub_00000001416D4C50(char* pBuffer)
{
    if (sub_0000000140CBAB50(pBuffer))
    {
        *pBuffer = 0x6C;
    }
}
