extern "C" __declspec(dllimport) int CloseHandle(void*);

struct Object_140B40DC0
{
    virtual void Slot0(int nArg);
};
struct Object_140B57360{char unk0[0x10];void* hFile;char unk18[0x30];Object_140B40DC0* p48;char unk50[8];Object_140B40DC0* p58;};
void sub_0000000140B57360(Object_140B57360* pThis);   // 0x0000000140B57360

struct IAllocator_140B42660
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A file: closed through its Close, then the handle closed again if it is still open.
struct File_140B42660
{
    char unk0[0x10];
    void* hFile;                            // 0x10
    char unk18[0x48];

    ~File_140B42660()
    {
        sub_0000000140B57360(reinterpret_cast<Object_140B57360*>(this));
        if (hFile != (void*)-1)
        {
            CloseHandle(hFile);
            hFile = (void*)-1;
        }
    }
};

// Memory from an allocator, freed through it.
struct Buffer_140B42660
{
    IAllocator_140B42660* pAllocator;       // 0x00
    void* pData;                            // 0x08
    unsigned long long nSize;               // 0x10

    ~Buffer_140B42660() { pAllocator->Free(pData); }
};

// Memory from an allocator whose pointer's low bit says it is not owned.
struct TaggedBuffer_140B42660
{
    union
    {
        unsigned char bNotOwned : 1;
        unsigned long long nAllocator;      // 0x00
    };
    void* pData;                            // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18

    ~TaggedBuffer_140B42660()
    {
        if (!bNotOwned)
            ((IAllocator_140B42660*)(nAllocator & ~1ull))->Free(pData);
    }
};

struct FileStream_140B42660
{
    File_140B42660 tFile;                   // 0x00
    char unk60[0x10];
    Buffer_140B42660 tBuffer;               // 0x70
};

struct Archive_140B42660
{
    char unk00[0x10];
    TaggedBuffer_140B42660 tFirst;          // 0x10
    TaggedBuffer_140B42660 tSecond;         // 0x30
    char unk50[0x10];
    FileStream_140B42660 tData;             // 0x60
    FileStream_140B42660 tIndex;            // 0xE8
    File_140B42660 tPatch;                  // 0x170
    File_140B42660 tLog;                    // 0x1D0

    ~Archive_140B42660();
};

// 0x0000000140B42660
Archive_140B42660::~Archive_140B42660()
{
}
