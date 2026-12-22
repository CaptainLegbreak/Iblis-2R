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

struct SharedPtr_14005A5C0
{
    void* pObject;    // 0x00
    void* pCount;     // 0x08
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void* sub_000000014131BF80();   // 0x000000014131BF80
void sub_00000001413200F0(void* pRegistry, String_140035890* pName, String_140035890* pDefault, void* pUnused, int nFlags);   // 0x00000001413200F0
void sub_00000001415DAC80();   // 0x00000001415DAC80
extern SharedPtr_14005A5C0 g_0000000141EBD590;   // 0x0000000141EBD590
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// Static initializer for the "Log.DefaultLevel" setting: clears its handle, registers the
// name with an empty default, then registers the handle's destructor.
// 0x000000014005A5C0
void sub_000000014005A5C0()
{
    {
        String_140035890 tDefault;
        sub_000000014005CDA0(&tDefault, g_00000001415F6C40, 0);
        String_140035890 tName;
        sub_000000014005CDA0(&tName, "Log.DefaultLevel", 16);
        g_0000000141EBD590.pObject = nullptr;
        g_0000000141EBD590.pCount = nullptr;
        void* pUnused;
        sub_00000001413200F0(sub_000000014131BF80(), &tName, &tDefault, pUnused, 0x11);
    }
    atexit(sub_00000001415DAC80);
}
