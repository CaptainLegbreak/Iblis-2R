// Grows an owner's array of 24-byte entries to at least n (AkArray::Resize inlined: entries past the new size are
// destroyed, new ones zeroed in place, the storage grown by half again plus 8 when full); returns false only when
// growing fails.
#include <new>

typedef void (*Free_0000000140797EC0)(void* pMemory, int nFlags);
extern Free_0000000140797EC0 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

struct TripleArray_14077ED80;
bool sub_000000014077ED80(TripleArray_14077ED80* pArray, unsigned int nCount);   // 0x000000014077ED80

struct Entry_140E89A40
{
    void* pBuffer;                          // 0x00
    void* pValue;                           // 0x08
    int nValue;                             // 0x10

    Entry_140E89A40() : pBuffer(nullptr), pValue(nullptr), nValue(0) {}
    ~Entry_140E89A40()
    {
        if (pBuffer)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pBuffer, 0);
            else
                sub_0000000140771F10(pBuffer, 0);
            pBuffer = nullptr;
        }
    }
};

struct EntryArray_140E89A40
{
    Entry_140E89A40* pData;                 // 0x00
    unsigned int nLength;                   // 0x08
    unsigned int nReserved;                 // 0x0C

    bool GrowArray(unsigned int nCount) { return sub_000000014077ED80((TripleArray_14077ED80*)this, nCount); }

    bool Resize(unsigned int nSize)
    {
        const unsigned int nItems = nLength;
        if (nSize < nItems)
        {
            for (unsigned int i = nSize; i < nItems; ++i)
                pData[i].~Entry_140E89A40();
        }
        else if (nSize > nItems)
        {
            if (nSize > nReserved)
            {
                if (nReserved == 0)
                {
                    if (!GrowArray(nSize))
                        return false;
                }
                else
                {
                    unsigned int nGrow;
                    if (!nSize)
                        nGrow = 8;
                    else
                    {
                        nGrow = nSize + 8 + (nSize >> 1);
                        if (nGrow < nSize)
                            return false;
                    }
                    if (!GrowArray(nGrow))
                        return false;
                }
            }
            for (unsigned int i = nItems; i < nSize; ++i)
            {
                Entry_140E89A40* pEntry = &pData[i];
                if (pEntry)
                    new (pEntry) Entry_140E89A40();
            }
        }
        nLength = nSize;
        return true;
    }
};

struct Owner_140E89A40
{
    char unk00[0x08];
    EntryArray_140E89A40 tEntries;          // 0x08

    bool Reserve(unsigned int nSize);
};

// 0x0000000140E89A40
bool Owner_140E89A40::Reserve(unsigned int nSize)
{
    if (nSize > tEntries.nLength)
        return tEntries.Resize(nSize);
    return true;
}
