// iblis: eh:sc
// A directory record: a file record of type 1 with a pool of 0x148-byte entries (64 reserved at once) for its
// children; its path always ends in a slash.

#include <string.h>
#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    void reserve(unsigned long long nLength);   // 0x000000014005CEC0
    void push_back(char c)
    {
        const unsigned long long nNewSize = nSize + 1;
        reserve(nNewSize);
        pData[nSize] = c;
        pData[nNewSize] = '\0';
        nSize = nNewSize;
    }
};

struct StringView_140B23CA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_140B23CA0(const StringView_140B23CA0& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Buffer_140B23CA0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

// The file record (0x140B23CA0); its destructor is 0x140B23EB0.
struct File_140B23CA0
{
    const void* pVtbl;                      // 0x00
    String_140035890 tPath;                 // 0x08
    String_140035890 tName;                 // 0x30
    unsigned int nHash;                     // 0x58
    int nSerial;                            // 0x5C
    int nFlags;                             // 0x60
    File_140B23CA0* pParent;                // 0x68
    Buffer_140B23CA0 tChildren;             // 0x70

    File_140B23CA0(unsigned char nType, StringView_140B23CA0 tPathIn, unsigned long long nNameOffset, int nFlagsIn, File_140B23CA0* pParentIn);   // 0x0000000140B23CA0
    ~File_140B23CA0();   // 0x0000000140B23EB0
};

struct ListNode_140B23280
{
    ListNode_140B23280* pNext;              // 0x00
    ListNode_140B23280* pPrev;              // 0x08

    void Init()
    {
        pNext = this;
        pPrev = this;
    }
};

// The block pool of 0x140BC7EF0.
struct Pool_140B23280
{
    IAllocator_415AEB00* pAllocator;        // 0x00
    int nBlockSize;                         // 0x08
    int nChunkSize;                         // 0x0C
    int nAlign;                             // 0x10
    ListNode_140B23280 tFree;               // 0x18
    ListNode_140B23280 tUsed;               // 0x28
    void* aSlots[8];                        // 0x38
    void* pMemory;                          // 0x78
    long long n80;                          // 0x80
    long long n88;                          // 0x88
    int n90;                                // 0x90
    int nState;                             // 0x94
    _RTL_SRWLOCK tLock;                     // 0x98

    Pool_140B23280(int nBlockSizeIn, int nChunkSizeIn, int nAlignIn)
    {
        pAllocator = sub_0000000140BB4BD0();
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
    ~Pool_140B23280();
    void Reserve(unsigned int nRequired);   // 0x0000000140BC7EF0
    // iblis: differs the pool's own unit takes it as Pool_BC7EF0*; same layout
};

extern const char g_0000000141776A20[];   // 0x0000000141776A20

struct Directory_140B23280 : File_140B23CA0
{
    union { Pool_140B23280 tEntries; };     // 0x88

    Directory_140B23280(StringView_140B23CA0 tPathIn, unsigned long long nNameOffset, int nFlagsIn, File_140B23CA0* pParentIn);
};

// 0x0000000140B23280
Directory_140B23280::Directory_140B23280(StringView_140B23CA0 tPathIn, unsigned long long nNameOffset, int nFlagsIn, File_140B23CA0* pParentIn)
    : File_140B23CA0(1, tPathIn, nNameOffset, nFlagsIn, pParentIn)
{
    pVtbl = g_0000000141776A20;
    new (&tEntries) Pool_140B23280(0x148, 0x40, 8);
    tEntries.ReserveLocked(0x40);
    if (tPathIn.nSize)
    {
        const char c = tPath.pData[tPath.nSize - 1];
        if (c != '\\' && c != '/')
            tPath.push_back('/');
    }
}
