inline char ToLower_141435410(char c)
{
    return (unsigned char)(c - 'A') <= 'Z' - 'A' ? (char)(c + ('a' - 'A')) : c;
}

// Case-insensitive (ASCII) string equality; equal pointers are equal, a null string equals nothing else.
// 0x0000000141435410
bool sub_0000000141435410(const char* pLeft, const char* pRight)
{
    if (pLeft == pRight)
        return true;
    if (!pLeft || !pRight)
        return false;
    while (*pLeft && ToLower_141435410(*pRight) == ToLower_141435410(*pLeft))
    {
        ++pLeft;
        ++pRight;
    }
    return *pLeft == *pRight;
}
