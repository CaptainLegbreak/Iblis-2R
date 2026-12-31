static char ToLowerAscii(char c)
{
    if (0x41 <= c && c <= 0x5A)
        c = (char)(c + 0x20);
    return c;
}

// Compares two strings ignoring ASCII case; a null string sorts before any other.
// 0x00000001413A6740
int sub_00000001413A6740(const char* str1, const char* str2)
{
    if (str1 == nullptr)
    {
        if (str2 == nullptr)
            return 0;
        else
            return -1;
    }
    else if (str2 == nullptr)
    {
        return 1;
    }
    else
    {
        int rc;
        unsigned char c1, c2;
        for (;;)
        {
            c1 = (unsigned char)*str1;
            c2 = (unsigned char)*str2;
            if (c1 == 0)
            {
                if (c2 == 0)
                    return 0;
                else
                    return -1;
            }
            else if (c2 == 0)
            {
                return 1;
            }
            else
            {
                rc = (int)(unsigned char)ToLowerAscii(c1) - (int)(unsigned char)ToLowerAscii(c2);
                if (rc != 0)
                    return rc;
            }
            ++str1;
            ++str2;
        }
    }
}
