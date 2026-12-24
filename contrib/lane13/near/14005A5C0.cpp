extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Key_1400845E0;
struct SharedPtr_14154C460
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    SharedPtr_14154C460() : pObject(nullptr), pRep(nullptr) {}
};
struct Registries_141299B40
{
    void sub_0000000141299B40(const Key_1400845E0& tName, const Key_1400845E0& tHelp, bool bUnused, int nFlags);   // 0x0000000141299B40
};
Registries_141299B40* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs returns the console variable registries; its argument is unused
extern SharedPtr_14154C460 g_0000000141DCE1C0;   // 0x0000000141DCE1C0
void sub_000000014154C460();   // 0x000000014154C460
// iblis: differs registered with atexit, which passes nothing

// Static initializer: registers the Log.DefaultLevel console variable (type 0x11) and
// schedules its release at exit.
// 0x000000014005A4C0
void sub_000000014005A4C0()
{
    {
    String_1400357E0 tDescription;
    sub_000000014005CDB0(&tDescription, "", 0);
    String_1400357E0 tName;
    sub_000000014005CDB0(&tName, "Log.DefaultLevel", 0x10);
    g_0000000141DCE1C0 = SharedPtr_14154C460();
    Registries_141299B40* pRegistries = sub_00000001412959D0();
    pRegistries->sub_0000000141299B40(*reinterpret_cast<const Key_1400845E0*>(&tName),
        *reinterpret_cast<const Key_1400845E0*>(&tDescription), false, 0x11);
    }
    atexit(sub_000000014154C460);
}
