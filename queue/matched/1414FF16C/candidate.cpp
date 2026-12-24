// 0x00000001414FF16C
unsigned long long sub_00000001414FF16C(const char* szString, unsigned long long nMax)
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
