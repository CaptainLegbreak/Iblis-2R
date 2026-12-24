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

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_00000001412A3200(void* pObject, String_1400357E0* pName, int nFlags);   // 0x00000001412A3200
void sub_000000014154C630();   // 0x000000014154C630
extern char g_0000000141DCE1D8[];   // 0x0000000141DCE1D8

// Static initializer: builds the "Telemetry" object from its name, then registers its destructor.
// 0x000000014005A750
void sub_000000014005A750()
{
    {
        String_1400357E0 tName;
        sub_000000014005CDB0(&tName, "Telemetry", 9);
        sub_00000001412A3200(g_0000000141DCE1D8, &tName, 1);
    }
    atexit(sub_000000014154C630);
}
