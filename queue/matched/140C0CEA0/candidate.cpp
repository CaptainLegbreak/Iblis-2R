extern "C" __declspec(dllimport) int ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

struct Lock_140C44300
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

struct ReaderGuard_140C0CEA0
{
    Lock_140C44300* pLock = nullptr;        // 0x00
    bool bOwns = false;                     // 0x08

    ~ReaderGuard_140C0CEA0()
    {
        if (bOwns)
            pLock->UnlockReader();
    }
};

struct WriterGuard_140C0CEA0
{
    Lock_140C44300* pLock = nullptr;        // 0x00
    bool bOwns = false;                     // 0x08

    ~WriterGuard_140C0CEA0()
    {
        if (bOwns)
            ReleaseSemaphore(pLock->semaphore, 1, nullptr);
    }
};

struct Guard_140C44300
{
    ReaderGuard_140C0CEA0 tReader;          // 0x00
    WriterGuard_140C0CEA0 tWriter;          // 0x10
    unsigned kind;                          // 0x20
    unsigned mode;                          // 0x24
    bool dirty;                             // 0x28

    Guard_140C44300(unsigned nKind, unsigned nMode) : kind(nKind), mode(nMode), dirty(false) {}
};

struct Settings_140C0CEA0;
struct Message_141E0F938
{
    char pad00[0x18];
    Settings_140C0CEA0* p18;                // 0x18

    static Message_141E0F938* default_instance_;   // 0x0000000141E0F938
};

struct Store_140C0CEA0
{
    char pad00[0xF0];
    struct Values_140C0CEA0
    {
        void sub_0000000140C45F90(const Settings_140C0CEA0& tSettings, void* pString, Guard_140C44300* pGuard);   // 0x0000000140C45F90
    } tValues;                              // 0xF0
};

struct Object_140C0CEA0
{
    char pad0000[0x2AF8];
    Store_140C0CEA0* pStore;                // 0x2AF8
    char pad2B00[0x18];
    Settings_140C0CEA0* pSettings;          // 0x2B18

    const Settings_140C0CEA0& settings() const { return pSettings != nullptr ? *pSettings : *Message_141E0F938::default_instance_->p18; }
};

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// Clears the string and, when there is a store, reads the value for the current settings into it.
// 0x0000000140C0CEA0
void sub_0000000140C0CEA0(Object_140C0CEA0* pThis, void* pString)
{
    ((String_140035890*)pString)->assign("", 0);
    if (pThis->pStore)
    {
        Guard_140C44300 tGuard(0, 2);
        Store_140C0CEA0::Values_140C0CEA0* pValues = &pThis->pStore->tValues;
        pValues->sub_0000000140C45F90(pThis->settings(), pString, &tGuard);
    }
}
