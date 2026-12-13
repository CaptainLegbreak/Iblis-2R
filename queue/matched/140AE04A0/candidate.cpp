struct Obj { char pad[0x28]; int nPos; int nCount; };

// 0x0000000140AE04A0
bool sub_0000000140AE04A0(Obj* o, long long nPos, bool bForward)
{
    long long nCount = o->nCount;
    if (nPos < 0)
        nPos = 0;
    else if (nPos > nCount)
        nPos = nCount;
    o->nPos = (int)nPos;
    if (bForward)
    {
        if (nPos < nCount)
            return true;
    }
    else if (nPos > 0)
        return true;
    return false;
}
