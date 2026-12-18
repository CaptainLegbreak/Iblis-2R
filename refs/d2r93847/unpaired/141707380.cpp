// Writes the character 0x79 into the buffer when 0x140C4AA80 succeeds on it.

int sub_0000000140C4AA80(char* pBuffer);   // 0x0000000140C4AA80

// 0x0000000141707380
void sub_0000000141707380(char* pBuffer)
{
    if (sub_0000000140C4AA80(pBuffer))
    {
        *pBuffer = 0x79;
    }
}
