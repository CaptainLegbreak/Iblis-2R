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
struct SharedPtr_1415DB2C0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    SharedPtr_1415DB2C0() : pObject(nullptr), pRep(nullptr) {}
};
struct Shared_141321040;
struct Registries_141321040
{
    void sub_0000000141321040(const Key_140095180& tName, const Key_140095180& tHelp, bool bFlag, int nType, Shared_141321040& tOut);   // 0x0000000141321040
};
Registries_141321040* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs returns the console variable registries; its argument is unused
extern SharedPtr_1415DB2C0 g_0000000141EBD640;   // 0x0000000141EBD640
void sub_00000001415DB2C0();   // 0x00000001415DB2C0
// iblis: differs registered with atexit, which passes nothing

// Static initializer: registers the Global.CNFilterPII console variable (type 0x11) into its shared pointer and
// schedules its release at exit.
// 0x000000014005A990
void sub_000000014005A990()
{
    {
    String_140035890 tDescription;
    sub_000000014005CDA0(&tDescription, "Filter PII for CN", 0x11);
    String_140035890 tName;
    sub_000000014005CDA0(&tName, "Global.CNFilterPII", 0x12);
    g_0000000141EBD640 = SharedPtr_1415DB2C0();
    Registries_141321040* pRegistries = sub_000000014131BF80();
    pRegistries->sub_0000000141321040(*reinterpret_cast<const Key_140095180*>(&tName),
        *reinterpret_cast<const Key_140095180*>(&tDescription), false, 0x11, *reinterpret_cast<Shared_141321040*>(&g_0000000141EBD640));
    }
    atexit(sub_00000001415DB2C0);
}
