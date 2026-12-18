// Writes the character 0x7B into the buffer when 0x140C4B440 succeeds on it.

int sub_0000000140C4B440(char* pBuffer);   // 0x0000000140C4B440

// 0x000000014170AC70
void sub_000000014170AC70(char* pBuffer)
{
    if (sub_0000000140C4B440(pBuffer))
    {
        *pBuffer = 0x7B;
    }
}
