extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
bool sub_0000000140BC6280(const char* path);   // 0x0000000140BC6280

struct StringView_140B236A0
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140069D50
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    String_140069D50(const char* pText, unsigned long long nLength)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000009Aull;
        aBuffer[0] = 0;
        sub_000000014005CEC0((String_14005CEC0*)this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    ~String_140069D50()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    void Append(const StringView_140B236A0& tText)
    {
        sub_000000014005F130(this, (void*)tText.pData, tText.nSize);
    }
};

struct Folder_140B236A0
{
    void* p00;                      // 0x00
    StringView_140B236A0 tPath;     // 0x08
};

// Whether the named file exists in the folder (the folder's path with the name appended).
// 0x0000000140B236A0
bool sub_0000000140B236A0(const Folder_140B236A0* pFolder, const StringView_140B236A0* pName)
{
    bool bExists = false;
    String_140069D50 tPath(pFolder->tPath.pData, pFolder->tPath.nSize);
    tPath.Append(*pName);
    if (sub_0000000140BC6280(tPath.pData))
        bExists = true;
    return bExists;
}
