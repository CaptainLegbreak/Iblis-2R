static inline char ToUpper_140BA0300(char c)
{
    return static_cast<unsigned char>(c - 'a') <= 'z' - 'a' ? static_cast<char>(c - 0x20) : c;
}

// Compares at most nCount characters of two strings, ignoring ASCII case; true when they match.
// 0x0000000140BA0300
int sub_0000000140BA0300(const char* szLeft, const char* szRight, unsigned long long nCount)
{
    for (; *szLeft && *szRight; ++szLeft, --nCount, ++szRight)
    {
        if (!nCount)
            return true;
        unsigned char cLeft = *szLeft;
        unsigned char cRight = *szRight;
        if (cLeft >= 'a' && cLeft <= 'z')
            cLeft ^= 0x20;
        if (cRight >= 'a' && cRight <= 'z')
            cRight ^= 0x20;
        if (cLeft != cRight)
            break;
    }
    if (!nCount)
        return true;
    return ToUpper_140BA0300(*szRight) == ToUpper_140BA0300(*szLeft);
}
