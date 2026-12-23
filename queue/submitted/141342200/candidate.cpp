// iblis: std:c++17
#include <atomic>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10  negative: the text is in the inline buffer
    char aBuffer[16];                   // 0x18

    ~String()
    {
        if (nCapacity >= 0)
        {
            char* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// Counts the owners of a shared object.
struct RefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<long> nUses;            // 0x08
    std::atomic<long> nWeaks;           // 0x0C

    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                DeleteThis();
        }
    }
};

struct SharedPtr
{
    void* pObject;                      // 0x00
    RefCount* pCount;                   // 0x08

    ~SharedPtr()
    {
        if (pCount)
            pCount->Release();
    }
};

// A value that others may watch; its destructor takes it off its list first.
struct Watched
{
    void* pValue;                       // 0x00
    RefCount* pCount;                   // 0x08

    ~Watched();   // 0x000000014131F210
};

struct Command;
struct CommandRegistry
{
    virtual void Add(Command* pCommand);
    virtual void Remove(Command* pCommand);
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_00000001417F81F8[];   // 0x00000001417F81F8
extern const char g_00000001417F97B0[];   // 0x00000001417F97B0
extern const char g_00000001417F97B8[];   // 0x00000001417F97B8

struct Object
{
    const void* pVtbl;                  // 0x00

    ~Object() { pVtbl = g_00000001417320E0; }
};

// A console command: it is listed in a registry under its name for as long as it lives.
struct Command
{
    const void* pVtbl;                  // 0x00
    CommandRegistry* pRegistry;         // 0x08
    String tName;                       // 0x10

    ~Command()
    {
        pVtbl = g_00000001417F81F8;
        pRegistry->Remove(this);
    }
};

struct Command_141342200 : Object, Command
{
    void* p40;                          // 0x40
    String tHelp;                       // 0x48
    Watched aWatched70;                 // 0x70
    Watched aWatched80;                 // 0x80
    Watched aWatched90;                 // 0x90
    Watched aWatchedA0;                 // 0xA0
    Watched aWatchedB0;                 // 0xB0
    SharedPtr tC0;                      // 0xC0
    SharedPtr tD0;                      // 0xD0

    ~Command_141342200();
};

// Ends the command.
// 0x0000000141342200
Command_141342200::~Command_141342200()
{
    Object::pVtbl = g_00000001417F97B0;
    Command::pVtbl = g_00000001417F97B8;
    pRegistry->Remove(this);
}
