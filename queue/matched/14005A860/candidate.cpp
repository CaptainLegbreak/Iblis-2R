struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_00000001413297D0(void* pObject, String_140035890* pName, int nFlags);   // 0x00000001413297D0
void sub_00000001415DAE50();   // 0x00000001415DAE50
extern char g_0000000141EBD5A8[];   // 0x0000000141EBD5A8
extern const char g_00000001417F93F8[];   // 0x00000001417F93F8

// Static initializer: builds the "Telemetry" object from its name, then registers its destructor.
// 0x000000014005A860
void sub_000000014005A860()
{
    {
        String_140035890 tName;
        sub_000000014005CDA0(&tName, g_00000001417F93F8, 9);
        sub_00000001413297D0(g_0000000141EBD5A8, &tName, 1);
    }
    atexit(sub_00000001415DAE50);
}
