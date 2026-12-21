extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140BC7BB0_Object;
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
extern _RTL_SRWLOCK g_0000000141E530D8;   // 0x0000000141E530D8
extern char g_0000000141E53040[];   // 0x0000000141E53040

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// A string with a 12-character buffer of its own; the capacity's top bit marks that buffer.
struct String12_1409AB1D0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    String12_1409AB1D0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Cull) { aBuffer[0] = 0; }
};

// A string with a 15-character buffer of its own.
struct String15_1409AB1D0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    String15_1409AB1D0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
};

struct Object_1409AB1D0
{
    String12_1409AB1D0 tName;               // 0x0000
    char unk0x0030[0x1A58 - 0x30];
    String15_1409AB1D0 tText;               // 0x1A58
    char unk0x1A80[0x1AE8 - 0x1A80];
    unsigned long long n1AE8;               // 0x1AE8
    unsigned long long n1AF0;               // 0x1AF0
    unsigned long long n1AF8;               // 0x1AF8
    unsigned long long n1B00;               // 0x1B00
    bool b1B08;                             // 0x1B08
    unsigned long long nRefCount;           // 0x1B10
    char unk0x1B18[0x1B38 - 0x1B18];

    Object_1409AB1D0() : n1AE8(0), n1AF0(0), n1AF8(0), n1B00(0), b1B08(false), nRefCount(1) {}
};

// Takes a cleared object from the shared pool (under its lock) and constructs it with one reference.
// 0x00000001409AB1D0
Object_1409AB1D0* sub_00000001409AB1D0()
{
    AcquireSRWLockExclusive(&g_0000000141E530D8);
    void* pMemory = sub_0000000140BC8000((sub_0000000140BC7BB0_Object*)g_0000000141E53040);
    ReleaseSRWLockExclusive(&g_0000000141E530D8);
    memset(pMemory, 0, sizeof(Object_1409AB1D0));
    return new (pMemory) Object_1409AB1D0();
}
