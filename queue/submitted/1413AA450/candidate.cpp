extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Settings_1413AA450
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179
};

// The log settings, held by a shared pointer.
struct SharedPtr_1415DB2C0
{
    Settings_1413AA450* pObject;            // 0x00
    void* pRefCount;                        // 0x08
};
extern SharedPtr_1415DB2C0 g_0000000141EBD640;   // 0x0000000141EBD640
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

// A network address; its name is a string with in-place storage (negative capacity: in place).
struct Address_13463A0
{
    unsigned int type;                      // 0x00
    unsigned int pad4;
    char* name;                             // 0x08
    unsigned long long length;              // 0x10
    long long nCapacity;                    // 0x18
    char pad20[0x10];
    unsigned int ipv4;                      // 0x30
    unsigned short port;                    // 0x34

    ~Address_13463A0()
    {
        if (nCapacity >= 0)
        {
            char* p = name;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Source_1413AA450
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Address_13463A0 GetAddress();   // 0x20
};

String_140035890* sub_00000001413463A0(Address_13463A0* p, String_140035890* out);   // 0x00000001413463A0
void sub_00000001413AFC60(String_140035890* pText);   // 0x00000001413AFC60

// Formats the source's address into the string and, when it is not empty and logging is on, passes it on.
// 0x00000001413AA450
String_140035890* sub_00000001413AA450(String_140035890* pOut, Source_1413AA450* pSource)
{
    sub_00000001413463A0(&pSource->GetAddress(), pOut);
    if (pOut->nSize)
    {
        if (g_0000000141EBD640.pObject && (bool)((g_0000000141EBD640.pObject->nFlags >> 4) & 1) && g_0000000141EBD620)
            GetCurrentThreadId();
        if (g_0000000141EBD640.pObject->bEnabled)
            sub_00000001413AFC60(pOut);
    }
    return pOut;
}
