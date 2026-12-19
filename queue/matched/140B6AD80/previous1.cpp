extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)


int sub_0000000140BC5FB0(void* pFirst, void* pSecond);   // 0x0000000140BC5FB0

static inline const char* FindChar_0000000140B6AD80(const char* pString, char c)
{
    char ch = *pString;
    while (ch != c)
    {
        if (!ch)
            return nullptr;
        ch = *++pString;
    }
    return pString;
}

// True for a name made of 16 hex digits followed by ".lru".
// 0x0000000140B6AD80
bool sub_0000000140B6AD80(const char* pName)
{
    if (strlen(pName) < 20)
        return false;
    unsigned long long nDigits = 0;
    for (; pName[nDigits]; ++nDigits)
    {
        if (!FindChar_0000000140B6AD80("0123456789aAbBcCdDeEfF", pName[nDigits]))
            break;
    }
    if (nDigits != 16)
        return false;
    return sub_0000000140BC5FB0((void*)(pName + 16), (void*)".lru") == 0;
}
