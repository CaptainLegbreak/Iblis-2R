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
struct RefCount_14129A080;
struct CVar_14129A080;
struct Shared_14129A080
{
    CVar_14129A080* pObject;                // 0x00
    RefCount_14129A080* pRep;               // 0x08

    Shared_14129A080() : pObject(nullptr), pRep(nullptr) {}
};
struct Registries_14129A080
{
    void sub_000000014129A080(const Key_1400845E0& tName, const Key_1400845E0& tDescription, unsigned int nFlags, int nType, Shared_14129A080& tOut);   // 0x000000014129A080
};
Registries_14129A080* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs returns the console variable registries; its argument is unused
extern Shared_14129A080 g_0000000141DCE1B0;   // 0x0000000141DCE1B0
void sub_000000014154C4D0();   // 0x000000014154C4D0
// iblis: differs registered with atexit, which passes nothing

// Static initializer: registers the Internal.Global.LogLevel console variable (type 0x11) into its shared pointer
// and schedules its release at exit.
// 0x000000014005A5B0
void sub_000000014005A5B0()
{
    {
    String_1400357E0 tDescription;
    sub_000000014005CDB0(&tDescription, "Sets the global log level, any logs outside this wont be logged even if the source level is enabled", 0x63);
    String_1400357E0 tName;
    sub_000000014005CDB0(&tName, "Internal.Global.LogLevel", 0x18);
    g_0000000141DCE1B0 = Shared_14129A080();
    Registries_14129A080* pRegistries = sub_00000001412959D0();
    pRegistries->sub_000000014129A080(*reinterpret_cast<const Key_1400845E0*>(&tName),
        *reinterpret_cast<const Key_1400845E0*>(&tDescription), 0, 0x11, g_0000000141DCE1B0);
    }
    atexit(sub_000000014154C4D0);
}
