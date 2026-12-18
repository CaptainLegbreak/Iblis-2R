// strchr: the first occurrence of the character in the string, or null.

// 0x0000000141227730
const char* sub_0000000141227730(const char* szString, char cFind)
{
    while (*szString != cFind)
    {
        if (!*szString)
        {
            return nullptr;
        }
        ++szString;
    }
    return szString;
}
