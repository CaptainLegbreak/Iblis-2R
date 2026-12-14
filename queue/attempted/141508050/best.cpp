struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct String_141508050
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141508050(const void* pSource, unsigned long long nCount)
    {
        sub_000000014005CDA0(this, pSource, nCount);
    }
    ~String_141508050()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct File_141508050
{
    char aUnknown00[0x58];
    char tStream[8];            // 0x58
};

// fwrite-style: copies the bytes into a string and appends them to the file's stream.
// 0x0000000141508050
unsigned long long sub_0000000141508050(const void* pBuffer, unsigned long long nSize, unsigned long long nCount, File_141508050* pFile)
{
    unsigned long long nBytes = nSize;
    nBytes *= nCount;
    String_141508050 tText(pBuffer, nBytes);
    sub_0000000140326C60(reinterpret_cast<sub_0000000140326C60_Stream*>(pFile->tStream), tText.pData, tText.nSize);
    return nBytes;
}
