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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Entry_140BE7460;
struct Entries_140BE7460
{
    char pad00[0x18];
    Entry_140BE7460** ppEntries;            // 0x18
    int nEntries;                           // 0x20
};
struct D2Object140BE58B0Strc
{
    char pad00[0x18];
    Entries_140BE7460* pEntries;            // 0x18
};
extern D2Object140BE58B0Strc* SubscribeResponse_default_instance_;   // 0x0000000141D20BA8
// the recorded body, so the caller knows which registers it leaves alone
// 0x0000000140BE58B0
static __declspec(noinline) Entries_140BE7460* sub_0000000140BE58B0(D2Object140BE58B0Strc* pObject)
{
    if (pObject->pEntries)
        return pObject->pEntries;
    return SubscribeResponse_default_instance_->pEntries;
}

struct String_140BE7460
{
    void* p00;                              // 0x00  not set here
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18
    char aBuffer[16];                       // 0x20

    __forceinline String_140BE7460()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    __forceinline ~String_140BE7460()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
bool sub_0000000140BE7170(Entry_140BE7460* pEntry, String_140BE7460* pText);   // 0x0000000140BE7170
void sub_0000000140B8CBA0();   // 0x0000000140B8CBA0
void sub_00000001415346E0();   // 0x00000001415346E0
struct Initializer_140BE7460
{
    Initializer_140BE7460()
    {
        sub_0000000140B8CBA0();
        atexit(sub_00000001415346E0);
    }
};
struct Console_140BE7460;
extern Console_140BE7460 g_00000001424D9D90;   // 0x00000001424D9D90
void sub_0000000140B9AC30(Console_140BE7460* pConsole, const String_140BE7460* pText, bool bShow, int nChannel);   // 0x0000000140B9AC30
// iblis: differs the console prints a text object here, with its flag and channel
inline Console_140BE7460* GetConsole_140BE7460()
{
    static Initializer_140BE7460 s_tInit;
    return &g_00000001424D9D90;
}

// 0x0000000140BE7460
void sub_0000000140BE7460(void* pUnused1, void* pUnused2, D2Object140BE58B0Strc* pReply)
{
    for (int i = 0; i < sub_0000000140BE58B0(pReply)->nEntries; ++i)
    {
        Entry_140BE7460* pEntry = sub_0000000140BE58B0(pReply)->ppEntries[i];
        String_140BE7460 tText;
        if (sub_0000000140BE7170(pEntry, &tText))
            sub_0000000140B9AC30(GetConsole_140BE7460(), &tText, true, 0);
    }
}
