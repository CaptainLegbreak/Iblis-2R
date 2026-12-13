extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)

struct MemoryBlock_1409B5640
{
    void* p00;
    char* pData;                                   // 0x08
};

class MemoryStream_1409B5640
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual unsigned long long GetSize();          // 0x30

    char pad08[0x20];
    MemoryBlock_1409B5640* pBlock;                 // 0x28
    char pad30[0x08];
    unsigned long long nPosition;                  // 0x38

    unsigned long long Read(void* pDest, unsigned long long nSize);
};

// Copies the requested bytes from the current position; a read past the end only re-queries the size (the
// check's report is compiled out). Returns the requested size.
// 0x00000001409B5640
unsigned long long MemoryStream_1409B5640::Read(void* pDest, unsigned long long nSize)
{
    if (nPosition + nSize >= GetSize())
        GetSize();
    memcpy(pDest, pBlock->pData + nPosition, (unsigned int)nSize);
    return nSize;
}
