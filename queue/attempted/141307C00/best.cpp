// Under the owner's lock, while the owner is active, hands the source's two positions to the callback and then
// moves the source to its own current position; returns false when there is no active owner.
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Source_141307C00
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20(); virtual void Slot28();
    virtual unsigned long long GetFirst();   // 0x30
    virtual unsigned long long GetSecond();   // 0x38
    virtual void Seek(unsigned long long nPosition);   // 0x40
};

struct ICallable_141307C00
{
    virtual void Slot0();
    virtual void Invoke(const unsigned long long& nFirst, const unsigned long long& nSecond);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141307C00
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141307C00* Get() { return bOnHeap ? (ICallable_141307C00*)(nStorage & ~1ull) : (ICallable_141307C00*)this; }
};

struct Owner_141307C00
{
    char unk000[0x28];
    Function_141307C00 tCallback;           // 0x028
    char unk030[0xB1 - 0x30];
    bool bActive;                           // 0x0B1
    char unk0B2[0x1B8 - 0xB2];
    Source_141307C00* pSource;              // 0x1B8
    char unk1C0[8];
    char aLock[0x28];                       // 0x1C8
};

struct Lock_141307C00
{
    _RTL_CRITICAL_SECTION* pSection;
    explicit Lock_141307C00(_RTL_CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(pSection); }
    ~Lock_141307C00() { LeaveCriticalSection(pSection); }
};

struct Handle_141307C00
{
    char unk00[8];
    Owner_141307C00* pOwner;                // 0x08

    bool sub_0000000141307C00();
};

// 0x0000000141307C00
bool Handle_141307C00::sub_0000000141307C00()
{
    Owner_141307C00* p = pOwner;
    if (!p || !p->bActive)
        return false;
    Lock_141307C00 tLock((_RTL_CRITICAL_SECTION*)p->aLock);
    if (!p->pSource || !p->bActive)
        return true;
    p->tCallback.Get()->Invoke(p->pSource->GetFirst(), p->pSource->GetSecond());
    Source_141307C00* pSource = p->pSource;
    pSource->Seek(pSource->GetSecond());
    return true;
}
