// Writes the character 0x7A into the buffer when 0x140CBBE10 succeeds on it.

int sub_0000000140CBBE10(char* pBuffer);   // 0x0000000140CBBE10

// 0x0000000141709990
void sub_0000000141709990(char* pBuffer)
{
    if (sub_0000000140CBBE10(pBuffer))
    {
        *pBuffer = 0x7A;
    }
}
