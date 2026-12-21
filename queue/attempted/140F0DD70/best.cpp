// Grows an owner's array of 24-byte entries to at least n (AkArray::Resize inlined: entries past the new size are
// destroyed, new ones zeroed in place, the storage grown by half again plus 8 when full); returns false only when
// growing fails.
#include <new>

typedef void (*Free_0000000140808FE0)(void* pMemory, int nFlags);
extern Free_0000000140808FE0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

struct TripleArray_1407EFEA0;
bool sub_00000001407EFEA0(TripleArray_1407EFEA0* pArray, unsigned int nCount);   // 0x00000001407EFEA0

struct Entry_140F0DD70
{
    void* pBuffer;                          // 0x00
    void* pValue;                           // 0x08
    int nValue;                             // 0x10

    Entry_140F0DD70() : pBuffer(nullptr), pValue(nullptr), nValue(0) {}
    ~Entry_140F0DD70()
    {
        if (pBuffer)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pBuffer, 0);
            else
                sub_00000001407E3030(pBuffer, 0);
            pBuffer = nullptr;
        }
    }
};

struct EntryArray_140F0DD70
{
    Entry_140F0DD70* pData;                 // 0x00
    unsigned int nLength;                   // 0x08
    unsigned int nReserved;                 // 0x0C

    bool GrowArray(unsigned int nCount) { return sub_00000001407EFEA0((TripleArray_1407EFEA0*)this, nCount); }

    bool Resize(unsigned int nSize)
    {
        const unsigned int nItems = nLength;
        if (nSize < nItems)
        {
            for (unsigned int i = nSize; i < nItems; ++i)
                pData[i].~Entry_140F0DD70();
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
                Entry_140F0DD70* pEntry = &pData[i];
                if (pEntry)
                    new (pEntry) Entry_140F0DD70();
            }
        }
        nLength = nSize;
        return true;
    }
};

struct Owner_140F0DD70
{
    char unk00[0x08];
    EntryArray_140F0DD70 tEntries;          // 0x08

    bool Reserve(unsigned int nSize);
};

// 0x0000000140F0DD70
bool Owner_140F0DD70::Reserve(unsigned int nSize)
{
    if (nSize > tEntries.nLength)
        return tEntries.Resize(nSize);
    return true;
}
