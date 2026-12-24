struct Entry_140E58870
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    Entry_140E58870() : p00(nullptr), p08(nullptr) {}
    Entry_140E58870(const Entry_140E58870& other) : p00(nullptr), p08(nullptr)
    {
        p08 = other.p08;
        p00 = other.p00;
    }
};

struct List_140E58870
{
    Entry_140E58870* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14

    List_140E58870& operator=(const List_140E58870& other);
};

bool sub_00000001407A5400(List_140E58870* pArray, unsigned int nCount);   // 0x00000001407A5400

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Copy assignment: copies the other list's entries in (growing the storage when it is too small; on failure the
// list stays empty), then the field at 0x14.
// 0x0000000140E58870
List_140E58870& List_140E58870::operator=(const List_140E58870& other)
{
    if (&other != this)
    {
        Entry_140E58870* pDest = pData;
        Entry_140E58870* pSource = other.pData;
        unsigned int nCount = other.nSize;
        if (pSource != pDest)
        {
            nSize = 0;
            if (pSource && nCount)
            {
                if (nCount > nCapacity)
                {
                    if (!sub_00000001407A5400(this, nCount))
                        goto done;
                    pDest = pData;
                }
                nSize = nCount;
                for (unsigned int i = 0; i < nCount; ++i)
                {
                    new (pDest) Entry_140E58870(*pSource);
                    ++pDest;
                    ++pSource;
                }
            }
        }
    }
done:
    n14 = other.n14;
    return *this;
}
