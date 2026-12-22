extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Key_140095180;
struct RefCount_141320630;
struct CVar_141320630;
struct Shared_141320630
{
    CVar_141320630* pObject;                // 0x00
    RefCount_141320630* pRep;               // 0x08

    Shared_141320630() : pObject(nullptr), pRep(nullptr) {}
};
struct Registries_141320630
{
    void sub_0000000141320630(const Key_140095180& tName, const Key_140095180& tDescription, unsigned int nFlags, int nType, Shared_141320630& tOut);   // 0x0000000141320630
};
Registries_141320630* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs returns the console variable registries; its argument is unused
extern Shared_141320630 g_0000000141EBD580;   // 0x0000000141EBD580
// iblis: differs the global log level's shared pointer: object at +0, its count at +8
void sub_00000001415DACF0();   // 0x00000001415DACF0
// iblis: differs registered with atexit, which passes nothing

// Static initializer: registers the Internal.Global.LogLevel console variable (type 0x11) into its shared pointer
// and schedules its release at exit.
// 0x000000014005A6B0
void sub_000000014005A6B0()
{
    {
    String_140035890 tDescription;
    sub_000000014005CDA0(&tDescription, "Sets the global log level, any logs outside this wont be logged even if the source level is enabled", 0x63);
    String_140035890 tName;
    sub_000000014005CDA0(&tName, "Internal.Global.LogLevel", 0x18);
    g_0000000141EBD580 = Shared_141320630();
    Registries_141320630* pRegistries = sub_000000014131BF80();
    pRegistries->sub_0000000141320630(*reinterpret_cast<const Key_140095180*>(&tName),
        *reinterpret_cast<const Key_140095180*>(&tDescription), 0, 0x11, g_0000000141EBD580);
    }
    atexit(sub_00000001415DACF0);
}
