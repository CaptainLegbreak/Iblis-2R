// The two flags a resource path implies: whether it is a global prop, and whether it is not a character asset.
// A flag the caller passes as 0xFF is worked out from the path.
struct PathFlags_1408933F0
{
    unsigned char bGlobalProp;
    unsigned char bNotCharacter;

    PathFlags_1408933F0(unsigned char bProp, unsigned char bNotChar) : bGlobalProp(bProp), bNotCharacter(bNotChar) {}
};

// strncmp as written inline: stops at the end of the text or the first difference.
inline int CompareN_1408933F0(const char* szText, const char* szPattern, unsigned long long nLength)
{
    while (nLength--)
    {
        int c1 = (unsigned char)*szText++;
        int c2 = (unsigned char)*szPattern++;
        if (!c1 || c1 != c2)
            return c1 - c2;
    }
    return 0;
}

// 0x00000001408933F0
PathFlags_1408933F0 sub_00000001408933F0(const char* szPath, unsigned char bGlobalProp, unsigned char bNotCharacter)
{
    if (bGlobalProp == 0xFF)
    {
        bGlobalProp = 0;
        for (const char* p = szPath; *p; ++p)
        {
            if (!CompareN_1408933F0(p, "/global/prop/", 13))
            {
                bGlobalProp = 1;
                break;
            }
        }
    }
    if (bNotCharacter == 0xFF)
    {
        bNotCharacter = 1;
        for (const char* p = szPath; *p; ++p)
        {
            if (!CompareN_1408933F0(p, "/character/", 11))
            {
                bNotCharacter = 0;
                break;
            }
        }
    }
    return PathFlags_1408933F0(bGlobalProp, bNotCharacter);
}
