// 0x000000014122A980
bool sub_000000014122A980(const char* szPath)
{
    if (szPath[0] == '/' || szPath[0] == '\\')
    {
        return true;
    }

    if (szPath[0] && szPath[1] == ':' && (szPath[2] == '/' || szPath[2] == '\\'))
    {
        return true;
    }

    return false;
}
