extern "C" __declspec(dllimport) int ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

struct Lock_140BC8ED0
{
    void* srw;                              // 0x00
    unsigned long long readers;             // 0x08
    void* semaphore;                        // 0x10

    void UnlockReader()
    {
        AcquireSRWLockExclusive(this);
        if (--readers == 0)
            ReleaseSemaphore(semaphore, 1, nullptr);
        ReleaseSRWLockExclusive(this);
    }
};

struct ReaderGuard_140B921D0
{
    Lock_140BC8ED0* pLock = nullptr;        // 0x00
    bool bOwns = false;                     // 0x08

    ~ReaderGuard_140B921D0()
    {
        if (bOwns)
            pLock->UnlockReader();
    }
};

struct WriterGuard_140B921D0
{
    Lock_140BC8ED0* pLock = nullptr;        // 0x00
    bool bOwns = false;                     // 0x08

    ~WriterGuard_140B921D0()
    {
        if (bOwns)
            ReleaseSemaphore(pLock->semaphore, 1, nullptr);
    }
};

struct Guard_140BC8ED0
{
    ReaderGuard_140B921D0 tReader;          // 0x00
    WriterGuard_140B921D0 tWriter;          // 0x10
    unsigned kind;                          // 0x20
    unsigned mode;                          // 0x24
    bool dirty;                             // 0x28

    Guard_140BC8ED0(unsigned nKind, unsigned nMode) : kind(nKind), mode(nMode), dirty(false) {}
};

struct Settings_140B921D0;
struct Message_141D20718
{
    char pad00[0x18];
    Settings_140B921D0* p18;                // 0x18

    static Message_141D20718* default_instance_;   // 0x0000000141D20718
};

struct Store_140B921D0
{
    char pad00[0xF0];
    struct Values_140B921D0
    {
        void sub_0000000140BCAB60(const Settings_140B921D0& tSettings, void* pString, Guard_140BC8ED0* pGuard);   // 0x0000000140BCAB60
    } tValues;                              // 0xF0
};

struct Object_140B921D0
{
    char pad0000[0x2878];
    Store_140B921D0* pStore;                // 0x2AF8
    char pad2B00[0x18];
    Settings_140B921D0* pSettings;          // 0x2B18

    const Settings_140B921D0& settings() const { return pSettings != nullptr ? *pSettings : *Message_141D20718::default_instance_->p18; }
};

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// Clears the string and, when there is a store, reads the value for the current settings into it.
// 0x0000000140B921D0
void sub_0000000140B921D0(Object_140B921D0* pThis, void* pString)
{
    ((String_1400357E0*)pString)->assign("", 0);
    if (pThis->pStore)
    {
        Guard_140BC8ED0 tGuard(0, 2);
        Store_140B921D0::Values_140B921D0* pValues = &pThis->pStore->tValues;
        pValues->sub_0000000140BCAB60(pThis->settings(), pString, &tGuard);
    }
}
