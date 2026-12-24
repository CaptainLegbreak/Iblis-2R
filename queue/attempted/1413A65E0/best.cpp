inline char ToLower_1413A65E0(char c)
{
    return (unsigned char)(c - 'A') <= 'Z' - 'A' ? (char)(c + ('a' - 'A')) : c;
}

// Case-insensitive (ASCII) string equality; equal pointers are equal, a null string equals nothing else.
// 0x00000001413A65E0
bool sub_00000001413A65E0(const char* pLeft, const char* pRight)
{
    if (pLeft == pRight)
        return true;
    if (!pLeft || !pRight)
        return false;
    while (*pLeft && ToLower_1413A65E0(*pRight) == ToLower_1413A65E0(*pLeft))
    {
        ++pLeft;
        ++pRight;
    }
    return *pLeft == *pRight;
}
