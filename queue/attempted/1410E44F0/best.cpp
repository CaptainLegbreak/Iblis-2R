typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Reader_1410E44F0
{
    virtual void Slot0();
    virtual unsigned long long Read(void* pBuffer, unsigned long long nSize);
};

struct Table_1410E44F0
{
    unsigned int nCount;                    // 0x00
    unsigned int nUnused04;                 // 0x04
    int nVersion;                           // 0x08
    char pad0C[4];
    void* pData;                            // 0x10

    bool Load(Reader_1410E44F0* pReader, int nVersion);
};

// Reads the 8-byte header (entry count), then a 4-byte size that must equal count * 8, then that many bytes into a
// 64-byte-aligned block. Clears the data pointer and fails on any short read or mismatch.
// 0x00000001410E44F0
bool Table_1410E44F0::Load(Reader_1410E44F0* pReader, int nVersionIn)
{
    nVersion = nVersionIn;
    if (pReader->Read(this, 8) == 8)
    {
        unsigned int nSize = nCount << 3;
        unsigned long long nBytes = nSize;
        if (nSize)
        {
            pData = Allocate(nBytes, 0x40);
            if (pData)
            {
                unsigned int nStored = 0;
                if (pReader->Read(&nStored, 4) == 4 && nStored == nSize && pReader->Read(pData, nBytes) == nBytes)
                    return true;
            }
        }
    }
    pData = nullptr;
    return false;
}
