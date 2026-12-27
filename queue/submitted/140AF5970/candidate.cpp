// The shape follows the Debug build's source for this function and its two helpers (Iblis-2R-Debug 0x14363ED40,
// 0x14363F1C0 and 0x14363F3F0).
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140AF0890(const void* key, unsigned long long length, unsigned int* pc, unsigned int* pb);   // 0x0000000140AF0890
unsigned int sub_0000000140AF0300(const void* key, unsigned long long length, unsigned int initval);   // 0x0000000140AF0300

// A checked block of the key mapping table: its size and hash, then its bytes.
struct Block_140AF5970
{
    unsigned int nSize;                     // 0x00
    unsigned int nHash;                     // 0x04
};

struct Header_140AF5970
{
    unsigned short nVersion;                // 0x00
    unsigned char nBucket;                  // 0x02
    unsigned char nFlags;                   // 0x03
    unsigned char nLengthBytes;             // 0x04
    unsigned char nLocationBytes;           // 0x05
    unsigned char nKeyBytes;                // 0x06
    unsigned char nSegmentBits;             // 0x07
    unsigned long long nMaxFileOffset;      // 0x08
};

struct SortedEntry_140AF5970
{
    unsigned char aBytes[18];
};

struct UpdateEntry_140AF5970
{
    unsigned int nHash;                     // 0x00
    unsigned char aBytes[20];               // 0x04
};

struct UpdatePage_140AF5970
{
    UpdateEntry_140AF5970 aEntries[21];     // 0x000
    unsigned char unk0x1F8[8];              // 0x1F8
};

inline unsigned long long AlignUp(unsigned long long nValue, unsigned long long nAlignment)
{
    return (nValue + nAlignment - 1) & ~(nAlignment - 1);
}

struct KeyTable_140AF5970
{
    char unk0x00[0x14];
    unsigned int nBucket;                   // 0x14
    char unk0x18[0x28];
    unsigned long long nMaxFileOffset;      // 0x40
    unsigned char* pData;                   // 0x48
    unsigned int nDataSize;                 // 0x50
    SortedEntry_140AF5970* pSorted;         // 0x58
    unsigned int nSorted;                   // 0x60
    UpdatePage_140AF5970* pUpdates;         // 0x68
    unsigned int nUpdatePages;              // 0x70

    int ParseSorted(unsigned long long nOffset, unsigned long long* pSize)
    {
        const unsigned long long nLeft = nDataSize - nOffset;
        if (nLeft < sizeof(Block_140AF5970))
        {
            sub_0000000140B57020("casc", 4, "<>", 0, "Truncated KMT sorted section detected.");
            return 9;
        }
        const Block_140AF5970* const pBlock = (const Block_140AF5970*)(pData + nOffset);
        if (nLeft < (unsigned long long)pBlock->nSize + sizeof(Block_140AF5970))
        {
            sub_0000000140B57020("casc", 4, "<>", 0, "Truncated KMT sorted section detected.");
            return 9;
        }
        pSorted = (SortedEntry_140AF5970*)(pData + nOffset + sizeof(Block_140AF5970));
        const SortedEntry_140AF5970* const pEntries = pSorted;
        nSorted = pBlock->nSize / (unsigned int)sizeof(SortedEntry_140AF5970);
        unsigned int nHash = 0;
        unsigned int nHash2 = 0;
        for (unsigned int i = 0; i < nSorted; ++i)
            sub_0000000140AF0890(&pEntries[i], sizeof(SortedEntry_140AF5970), &nHash, &nHash2);
        if (nHash != pBlock->nHash)
        {
            sub_0000000140B57020("casc", 4, "<>", 0, "Corruption detected in KMT file. (invalid sorted hash)");
            return 9;
        }
        *pSize = (unsigned long long)pBlock->nSize + sizeof(Block_140AF5970);
        return 0;
    }

    int ParseUpdates(unsigned long long nOffset)
    {
        const unsigned long long nLeft = nDataSize - nOffset;
        if (nLeft < 0x7800)
        {
            sub_0000000140B57020("casc", 4, "<>", 0, "Truncated KMT update section detected.");
            return 9;
        }
        pUpdates = (UpdatePage_140AF5970*)(pData + nOffset);
        const UpdatePage_140AF5970* const pPages = pUpdates;
        nUpdatePages = (unsigned int)(nLeft / sizeof(UpdatePage_140AF5970));
        bool bEnd = false;
        for (unsigned int i = 0; i < nUpdatePages; ++i)
        {
            const UpdatePage_140AF5970* const pPage = &pPages[i];
            for (unsigned int j = 0; j < 21; ++j)
            {
                const UpdateEntry_140AF5970* const pEntry = &pPage->aEntries[j];
                if (!pEntry->nHash)
                {
                    bEnd = true;
                    break;
                }
                unsigned int nHash = sub_0000000140AF0300(pEntry->aBytes, 19, 0);
                nHash |= 0x80000000;
                if (nHash != pEntry->nHash)
                {
                    sub_0000000140B57020("casc", 4, "<>", 0, "Corruption detected in KMT file. (invalid update hash)");
                    return 9;
                }
            }
            if (bEnd)
                break;
        }
        return 0;
    }

    int sub_0000000140AF5970();
};

// Checks a key mapping table that has been read whole and finds its sorted and updated parts.
// 0x0000000140AF5970
int KeyTable_140AF5970::sub_0000000140AF5970()
{
    if (nDataSize < sizeof(Block_140AF5970))
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Truncated KMT file detected.");
        return 9;
    }
    const Block_140AF5970* const pBlock = (const Block_140AF5970*)pData;
    if (nDataSize < (unsigned long long)pBlock->nSize + sizeof(Block_140AF5970))
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Truncated KMT file detected.");
        return 9;
    }
    unsigned int nHash = 0;
    unsigned int nHash2 = 0;
    sub_0000000140AF0890(pData + sizeof(Block_140AF5970), pBlock->nSize, &nHash, &nHash2);
    if (nHash != pBlock->nHash)
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Corruption detected in KMT file. (invalid hash)");
        return 9;
    }
    if (pBlock->nSize < sizeof(Header_140AF5970))
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Unsupported KMT format detected.");
        return 5;
    }
    const Header_140AF5970* const pHeader = (const Header_140AF5970*)(pData + sizeof(Block_140AF5970));
    if (pHeader->nBucket != nBucket)
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Corruption detected in KMT file. (invalid bucket index)");
        return 9;
    }
    if (pHeader->nVersion < 7)
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Unsupported KMT revision '%u' detected.", pHeader->nVersion);
        return 5;
    }
    if (pHeader->nLengthBytes != 4 || pHeader->nLocationBytes != 5 || pHeader->nKeyBytes != 9)
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Unable to support KMT revision '%u'.", pHeader->nVersion);
        return 5;
    }
    nMaxFileOffset = pHeader->nMaxFileOffset;
    unsigned long long nOffset = (unsigned long long)pBlock->nSize + sizeof(Block_140AF5970);
    nOffset = AlignUp(nOffset, 16);
    if (nOffset >= nDataSize)
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Truncated sorted section in KMT file detected.");
        return 9;
    }
    unsigned long long nSortedSize = 0;
    int nResult = ParseSorted(nOffset, &nSortedSize);
    if (nResult != 0)
        return nResult;
    nOffset += nSortedSize;
    nOffset = AlignUp(nOffset, 0x1000);
    if (nOffset >= nDataSize)
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Truncated updated section in KMT file detected.");
        return 9;
    }
    nResult = ParseUpdates(nOffset);
    if (nResult != 0)
        return nResult;
    return 0;
}
