// A 0x144-byte record copied as a whole.
struct Record_140C9EC40
{
    int aValues[0x144 / 4];
};

// Copies [pFirst, pLast) to pDest one record at a time; returns the end of the copy.
// 0x0000000140C9EC40
Record_140C9EC40* sub_0000000140C9EC40(const Record_140C9EC40* pFirst, const Record_140C9EC40* pLast, Record_140C9EC40* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}
