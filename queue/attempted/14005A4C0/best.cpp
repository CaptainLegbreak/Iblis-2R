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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct SharedPtr_14005A4C0
{
    void* pObject;    // 0x00
    void* pCount;     // 0x08
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void* sub_00000001412959D0();   // 0x00000001412959D0
void sub_0000000141299B40(void* pRegistry, String_1400357E0* pName, String_1400357E0* pDefault, void* pUnused, int nFlags);   // 0x0000000141299B40
void sub_000000014154C460();   // 0x000000014154C460
extern SharedPtr_14005A4C0 g_0000000141DCE1C0;   // 0x0000000141DCE1C0
extern const char g_0000000141568C30[];   // 0x0000000141568C30

// Static initializer for the "Log.DefaultLevel" setting: clears its handle, registers the
// name with an empty default, then registers the handle's destructor.
// 0x000000014005A4C0
void sub_000000014005A4C0()
{
    {
        String_1400357E0 tDefault;
        sub_000000014005CDB0(&tDefault, g_0000000141568C30, 0);
        String_1400357E0 tName;
        sub_000000014005CDB0(&tName, "Log.DefaultLevel", 16);
        g_0000000141DCE1C0.pObject = nullptr;
        g_0000000141DCE1C0.pCount = nullptr;
        void* pUnused;
        sub_0000000141299B40(sub_00000001412959D0(), &tName, &tDefault, pUnused, 0x11);
    }
    atexit(sub_000000014154C460);
}
