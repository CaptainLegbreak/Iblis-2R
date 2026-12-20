[[noreturn]] void sub_0000000140BBEC40();   // 0x0000000140BBEC40
// iblis: differs its body only calls abort(); the caller is laid out for a call that does not return

// A link of an intrusive list: the previous link, and the next object (bit 0 set or zero: the next link itself).
struct Link_140B27CC0
{
    Link_140B27CC0* pPrevLink;
    unsigned long long nNext;

    Link_140B27CC0* NextLink(int nLinkOffset)
    {
        if ((nNext & 1) == 0 && nNext != 0)
        {
            int nOffset = nLinkOffset >= 0 ? nLinkOffset
                                           : static_cast<int>(reinterpret_cast<unsigned long long>(this)) - static_cast<int>(pPrevLink->nNext);
            return reinterpret_cast<Link_140B27CC0*>(nNext + nOffset);
        }
        return reinterpret_cast<Link_140B27CC0*>(nNext & ~1ULL);
    }

    Link_140B27CC0* NextLink()
    {
        if ((nNext & 1) == 0 && nNext != 0)
        {
            int nOffset = static_cast<int>(reinterpret_cast<unsigned long long>(this)) - static_cast<int>(pPrevLink->nNext);
            return reinterpret_cast<Link_140B27CC0*>(nNext + nOffset);
        }
        return reinterpret_cast<Link_140B27CC0*>(nNext & ~1ULL);
    }

    void Unlink()
    {
        if (pPrevLink != nullptr)
        {
            NextLink()->pPrevLink = pPrevLink;
            pPrevLink->nNext = nNext;
            pPrevLink = nullptr;
            nNext = 0;
        }
    }
};

enum
{
    LINK_AFTER = 1,
    LINK_BEFORE = 2,
};

// An intrusive list whose objects are their own links; the terminator link stands for the null object.
struct List_140B27CC0
{
    int nLinkOffset;                    // 0x00
    Link_140B27CC0 tTerminator;         // 0x08

    Link_140B27CC0* Link(Link_140B27CC0* pObject)
    {
        return pObject ? pObject : &tTerminator;
    }

    void LinkNode(Link_140B27CC0* pObject, unsigned int nLinkType, Link_140B27CC0* pExisting);
};

// Links pObject after or before pExisting (the terminator when null), unlinking it first.
// 0x0000000140B27CC0
void List_140B27CC0::LinkNode(Link_140B27CC0* pObject, unsigned int nLinkType, Link_140B27CC0* pExisting)
{
    Link_140B27CC0* pLink = Link(pObject);
    Link_140B27CC0* pExistingLink = &tTerminator;
    pLink->Unlink();
    if (pExisting)
        pExistingLink = pExisting;
    switch (nLinkType)
    {
    case LINK_AFTER:
        pLink->pPrevLink = pExistingLink;
        pLink->nNext = pExistingLink->nNext;
        pExistingLink->NextLink(nLinkOffset)->pPrevLink = pLink;
        pExistingLink->nNext = reinterpret_cast<unsigned long long>(pObject);
        break;
    case LINK_BEFORE:
    {
        Link_140B27CC0* pPrevLink = pExistingLink->pPrevLink;
        pLink->pPrevLink = pPrevLink;
        pLink->nNext = pPrevLink->nNext;
        pPrevLink->nNext = reinterpret_cast<unsigned long long>(pObject);
        pExistingLink->pPrevLink = pLink;
    }
        break;
    default:
        sub_0000000140BBEC40();
    }
}
