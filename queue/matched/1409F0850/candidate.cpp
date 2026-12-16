extern "C" int __cdecl strncmp(const char* szLeft, const char* szRight, unsigned long long nCount);

extern const char* const g_00000001416603D0[0x4A];   // 0x00000001416603D0

// Returns the index of the first of the 0x4A names that starts with nLength characters of szName, or 0x4B. The
// names are grouped by first letter: the search stops at the end of the group that szName's first letter opens.
// 0x00000001409F0850
int sub_00000001409F0850(const char* szName, unsigned long long nLength)
{
    for (int i = 0; i < 0x4A; ++i)
    {
        if (g_00000001416603D0[i][0] == szName[0])
        {
            for (; i < 0x4A; ++i)
            {
                if (g_00000001416603D0[i][0] != szName[0])
                    return 0x4B;
                if (!strncmp(g_00000001416603D0[i], szName, nLength))
                    return i;
            }
        }
    }
    return 0x4B;
}
