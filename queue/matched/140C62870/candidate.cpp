// iblis: tls:exe
// Hands the text of every entry of the reply that has one to the console.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Entry_140C62870;
struct Entries_140C62870
{
    char pad00[0x18];
    Entry_140C62870** ppEntries;            // 0x18
    int nEntries;                           // 0x20
};
struct D2Object140C60CC0Strc
{
    char pad00[0x18];
    Entries_140C62870* pEntries;            // 0x18
};
extern D2Object140C60CC0Strc* SubscribeResponse_default_instance_;   // 0x0000000141E0FDB8
// the recorded body, so the caller knows which registers it leaves alone
// 0x0000000140C60CC0
static __declspec(noinline) Entries_140C62870* sub_0000000140C60CC0(D2Object140C60CC0Strc* pObject)
{
    if (pObject->pEntries)
        return pObject->pEntries;
    return SubscribeResponse_default_instance_->pEntries;
}

struct String_140C62870
{
    void* p00;                              // 0x00  not set here
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18
    char aBuffer[16];                       // 0x20

    __forceinline String_140C62870()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    __forceinline ~String_140C62870()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
bool sub_0000000140C62580(Entry_140C62870* pEntry, String_140C62870* pText);   // 0x0000000140C62580
void sub_0000000140C076F0();   // 0x0000000140C076F0
void sub_00000001415C2E80();   // 0x00000001415C2E80
struct Initializer_140C62870
{
    Initializer_140C62870()
    {
        sub_0000000140C076F0();
        atexit(sub_00000001415C2E80);
    }
};
struct Console_140C62870;
extern Console_140C62870 g_00000001425C9700;   // 0x00000001425C9700
void sub_0000000140C158F0(Console_140C62870* pConsole, const String_140C62870* pText, bool bShow, int nChannel);   // 0x0000000140C158F0
// iblis: differs the console prints a text object here, with its flag and channel
inline Console_140C62870* GetConsole_140C62870()
{
    static Initializer_140C62870 s_tInit;
    return &g_00000001425C9700;
}

// 0x0000000140C62870
void sub_0000000140C62870(void* pUnused1, void* pUnused2, D2Object140C60CC0Strc* pReply)
{
    for (int i = 0; i < sub_0000000140C60CC0(pReply)->nEntries; ++i)
    {
        Entry_140C62870* pEntry = sub_0000000140C60CC0(pReply)->ppEntries[i];
        String_140C62870 tText;
        if (sub_0000000140C62580(pEntry, &tText))
            sub_0000000140C158F0(GetConsole_140C62870(), &tText, true, 0);
    }
}
