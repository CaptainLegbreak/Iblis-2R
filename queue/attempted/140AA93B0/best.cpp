// iblis: eh:sc
// A directory record: a file record of type 1 with a pool of 0x148-byte entries (64 reserved at once) for its
// children; its path always ends in a slash.

#include <string.h>
#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    void reserve(unsigned long long nLength);   // 0x000000014005CEA0
    void push_back(char c)
    {
        const unsigned long long nNewSize = nSize + 1;
        reserve(nNewSize);
        pData[nSize] = c;
        pData[nNewSize] = '\0';
        nSize = nNewSize;
    }
};

struct StringView_140AA9DD0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_140AA9DD0(const StringView_140AA9DD0& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Buffer_140AA9DD0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

// The file record (0x140AA9DD0); its destructor is 0x140AA9FE0.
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

    File_140AA9DD0(unsigned char nType, StringView_140AA9DD0 tPathIn, unsigned long long nNameOffset, int nFlagsIn, File_140AA9DD0* pParentIn);   // 0x0000000140AA9DD0
    ~File_140AA9DD0();   // 0x0000000140AA9FE0
};

struct ListNode_140AA93B0
{
    ListNode_140AA93B0* pNext;              // 0x00
    ListNode_140AA93B0* pPrev;              // 0x08

    void Init()
    {
        pNext = this;
        pPrev = this;
    }
};

// The block pool of 0x140B4DB50.
struct Pool_140AA93B0
{
    IAllocator_415AEB00* pAllocator;        // 0x00
    int nBlockSize;                         // 0x08
    int nChunkSize;                         // 0x0C
    int nAlign;                             // 0x10
    ListNode_140AA93B0 tFree;               // 0x18
    ListNode_140AA93B0 tUsed;               // 0x28
    void* aSlots[8];                        // 0x38
    void* pMemory;                          // 0x78
    long long n80;                          // 0x80
    long long n88;                          // 0x88
    int n90;                                // 0x90
    int nState;                             // 0x94
    _RTL_SRWLOCK tLock;                     // 0x98

    Pool_140AA93B0(int nBlockSizeIn, int nChunkSizeIn, int nAlignIn)
    {
        pAllocator = sub_0000000140B3AC60();
        nBlockSize = nBlockSizeIn;
        nChunkSize = nChunkSizeIn;
        nAlign = nAlignIn;
        tFree.Init();
        tUsed.Init();
        memset(aSlots, 0, sizeof(aSlots));
        pMemory = nullptr;
        n80 = 0;
        n88 = 0;
        n90 = 0;
        nState = 1;
        InitializeSRWLock(&tLock);
    }
    void ReserveLocked(unsigned int nRequired)
    {
        AcquireSRWLockExclusive(&tLock);
        Reserve(nRequired);
        ReleaseSRWLockExclusive(&tLock);
    }
    ~Pool_140AA93B0();
    void Reserve(unsigned int nRequired);   // 0x0000000140B4DB50
    // iblis: differs the pool's own unit takes it as Pool_BC7EF0*; same layout
};

extern const char g_0000000141689838[];   // 0x0000000141689838

struct Directory_140AA93B0 : File_140AA9DD0
{
    union { Pool_140AA93B0 tEntries; };     // 0x88

    Directory_140AA93B0(StringView_140AA9DD0 tPathIn, unsigned long long nNameOffset, int nFlagsIn, File_140AA9DD0* pParentIn);
};

// 0x0000000140AA93B0
Directory_140AA93B0::Directory_140AA93B0(StringView_140AA9DD0 tPathIn, unsigned long long nNameOffset, int nFlagsIn, File_140AA9DD0* pParentIn)
    : File_140AA9DD0(1, tPathIn, nNameOffset, nFlagsIn, pParentIn)
{
    pVtbl = g_0000000141689838;
    new (&tEntries) Pool_140AA93B0(0x148, 0x40, 8);
    tEntries.ReserveLocked(0x40);
    if (tPathIn.nSize)
    {
        const char c = tPath.pData[tPath.nSize - 1];
        if (c != '\\' && c != '/')
            tPath.push_back('/');
    }
}
