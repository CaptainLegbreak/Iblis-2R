#include <atomic>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140C0D4A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140C0D4A0() : pData(aBuffer), nCapacity(15), bLocal(1) { SetSize(0); }
    void SetSize(unsigned long long n) { nSize = n; pData[n] = 0; }
    ~String_140C0D4A0()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Object_14008B440;
void sub_000000014008B440(Object_14008B440* pObject);   // 0x000000014008B440
struct Presence_140C0D4A0
{
    unsigned long long unk0x000[0x120 / 8];

    ~Presence_140C0D4A0() { sub_000000014008B440((Object_14008B440*)this); }
};

// A value that may be missing.
template <typename T>
struct Optional_140C0D4A0
{
    alignas(T) char aValue[sizeof(T)];
    bool bSet;

    Optional_140C0D4A0() : bSet(false) {}
    ~Optional_140C0D4A0()
    {
        if (bSet)
            ((T*)aValue)->~T();
        bSet = false;
    }
};
// What is known of an account.
struct Info_140C0D4A0
{
    unsigned int nRegion;                   // 0x000
    unsigned int nId;                       // 0x004
    String_140C0D4A0 tName;                 // 0x008
    Optional_140C0D4A0<String_140C0D4A0> tFullName;       // 0x030
    Optional_140C0D4A0<unsigned long long> tTime;         // 0x060
    Optional_140C0D4A0<Presence_140C0D4A0> tPresence;     // 0x070
    Optional_140C0D4A0<unsigned int> tFlags;              // 0x198

    Info_140C0D4A0() : nRegion(0), nId(0) {}
};
struct Identity_140C0D4A0;
struct Store_140C0D4A0
{
    bool sub_0000000140C48110(const Identity_140C0D4A0* pIdentity, Info_140C0D4A0* pInfo);   // 0x0000000140C48110
};

// The message that holds the identity; a message without one hands out the default instance's.
struct Holder_140C0D4A0
{
    char unk0x00[0x18];
    Identity_140C0D4A0* pIdentity;          // 0x18

    const Identity_140C0D4A0* Get() const { return pIdentity ? pIdentity : default_instance_->pIdentity; }
    static Holder_140C0D4A0* default_instance_;   // 0x0000000141E0F938
};
struct Session_140C0D4A0
{
    char unk0x000000[0xF0];
    Store_140C0D4A0 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct AccountStorage_140C0D4A0
{
    char unk0x0000[0x2AF8];
    Session_140C0D4A0* pSession;            // 0x2AF8
    Holder_140C0D4A0 tHolder;               // 0x2B00

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// The number of the account that is signed in, or 0.
// 0x0000000140C0D4A0
unsigned int sub_0000000140C0D4A0(AccountStorage_140C0D4A0* pThis)
{
    unsigned int nId = 0;
    if (pThis->IsReady())
    {
        Info_140C0D4A0 tInfo;
        Store_140C0D4A0& tStore = pThis->pSession->tStore;
        if (tStore.sub_0000000140C48110(pThis->tHolder.Get(), &tInfo))
            nId = tInfo.nId;
    }
    return nId;
}
