// iblis: eh:sc
// A file path record: copies the path with its backslashes made forward slashes, keeps the part from nNameOffset as
// its name, hashes the type, the parent's hash and the path (FNV-1a), and takes the next serial number.
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = '\0';
    }
    ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void Replace(char cFrom, char cTo);   // 0x0000000140AAA070
    char* begin() { return pData; }
    char* end() { return pData + nSize; }
    void Append(const char* pFirst, const char* pLast) { append(pFirst, pLast - pFirst); }
};

struct Buffer_140AA9DD0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    Buffer_140AA9DD0() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~Buffer_140AA9DD0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct StringView_140AA9DD0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

extern const char g_0000000141689870[];   // 0x0000000141689870

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of the function-local serial counter, spelled out as the compiler writes it. The plain static
// was tried and isn't equal: the compiler initialises the counter in the image data, where the original stores its zero
// on the first call. The footer stands in a namespace, as in 0x140089D50.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern int g_0000000141FA3B7C;   // 0x0000000141FA3B7C
extern volatile long g_0000000141FA3B80;   // 0x0000000141FA3B80

struct File_140AA9DD0
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tPath;                 // 0x08
    String_1400357E0 tName;                 // 0x30
    unsigned int nHash;                     // 0x58
    int nSerial;                            // 0x5C
    int nFlags;                             // 0x60
    File_140AA9DD0* pParent;                // 0x68
    Buffer_140AA9DD0 tChildren;             // 0x70

    File_140AA9DD0(unsigned char nType, const StringView_140AA9DD0& tPathIn, unsigned long long nNameOffset, int nFlagsIn, File_140AA9DD0* pParentIn);
};

inline unsigned int Fnv(unsigned int nHash, unsigned char nByte)
{
    return (nByte ^ nHash) * 0x1000193;
}

// 0x0000000140AA9DD0
File_140AA9DD0::File_140AA9DD0(unsigned char nType, const StringView_140AA9DD0& tPathIn, unsigned long long nNameOffset, int nFlagsIn, File_140AA9DD0* pParentIn)
    : pVtbl(g_0000000141689870)
{
    nFlags = nFlagsIn;
    pParent = pParentIn;
    tPath.assign(tPathIn.pData, tPathIn.nSize);
    tPath.Replace('\\', '/');
    tName.Append(tPath.begin() + nNameOffset, tPath.end());

    unsigned char b0, b1, b2, b3;
    if (pParentIn)
    {
        const unsigned int nParentHash = pParentIn->nHash;
        b0 = (unsigned char)nParentHash;
        b1 = (unsigned char)(nParentHash >> 8);
        b2 = (unsigned char)(nParentHash >> 16);
        b3 = (unsigned char)(nParentHash >> 24);
    }
    else
    {
        b0 = 0;
        b1 = 0;
        b2 = 0;
        b3 = 0;
    }
    unsigned int nValue = (unsigned int)nType;
    nValue = Fnv(nValue, b0);
    nValue = Fnv(nValue, b1);
    nValue = Fnv(nValue, b2);
    nValue = Fnv(nValue, b3);
    {
        const char* p = tPath.pData;
        unsigned long long n = tPath.nSize;
        while (n--)
            nValue = Fnv(nValue, (unsigned char)*p++);
    }
    nHash = nValue;

    if (g_0000000141FA3B7C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141FA3B7C);
        if (g_0000000141FA3B7C == -1)
        {
            g_0000000141FA3B80 = 0;
            crt::_Init_thread_footer(&g_0000000141FA3B7C);
        }
    }
    nSerial = _InterlockedExchangeAdd(&g_0000000141FA3B80, 1);
}
