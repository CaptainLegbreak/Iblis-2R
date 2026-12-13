// 0x000000014158D82C
unsigned long long sub_000000014158D82C(const char* szString, unsigned long long nMax)
{
    unsigned long long n = 0;
    if (*szString)
    {
        do
        {
            if (n == nMax)
            {
                break;
            }
            ++n;
        }
        while (szString[n]);
    }
    return n;
}
