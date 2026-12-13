struct sub_0000000140B221E0_Link
{
    sub_0000000140B221E0_Link* pPrevLink;
    unsigned long long nNext;   // bit 0 set (or zero): the next link itself; clear: the next object, reached by the link offset

    sub_0000000140B221E0_Link* NextLink()
    {
        if ((nNext & 1) == 0 && nNext != 0)
        {
            int nOffset = static_cast<int>(reinterpret_cast<unsigned long long>(this)) - static_cast<int>(pPrevLink->nNext);
            return reinterpret_cast<sub_0000000140B221E0_Link*>(nNext + nOffset);
        }
        return reinterpret_cast<sub_0000000140B221E0_Link*>(nNext & ~1ULL);
    }

    void Unlink();
};

// 0x0000000140B221E0
void sub_0000000140B221E0_Link::Unlink()
{
    if (pPrevLink != nullptr)
    {
        NextLink()->pPrevLink = pPrevLink;
        pPrevLink->nNext = nNext;
        pPrevLink = nullptr;
        nNext = 0;
    }
}
