// iblis: std:c++17
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with sixteen characters of its own; the top bit of the capacity marks that they are in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_14007A040() { nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0; }
    String_14007A040(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength); }
    ~String_14007A040()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

struct Uuid_141478BA0;
String_14007A040 sub_0000000141478BA0(const Uuid_141478BA0* pUuid);   // 0x0000000141478BA0
// iblis: differs returns the string by value, as this caller uses it
unsigned int sub_0000000141478AE0();   // 0x0000000141478AE0

bool sub_0000000141461DF0(const String_1400357E0& t);   // 0x0000000141461DF0
__forceinline void Move(String_14007A040& t, const String_14007A040& tFrom) { t.MoveFrom(const_cast<String_14007A040&>(tFrom)); }
void sub_0000000141481E80(unsigned int* pHash, const char* pData, unsigned long long nLength);   // 0x0000000141481E80
// Paul Hsieh's SuperFastHash with its last mixing.
struct Hasher
{
    unsigned int n;

    __forceinline explicit Hasher(unsigned int nSeed) : n(nSeed) {}
    __forceinline void Add(const char* p, unsigned long long nLength) { sub_0000000141481E80(&n, p, nLength); }
    __forceinline unsigned int Get()
    {
        unsigned int h = n;
        unsigned int& r = h;
        r ^= r << 3;
        r += r >> 5;
        r ^= r << 4;
        r += r >> 17;
        r ^= r << 25;
        return r + (r >> 6);
    }
};
struct Store
{
    virtual void Slot0();
    virtual bool IsTemporary();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Save(const String_14007A040& tKey, const String_14007A040& tValue);
    virtual bool Load(const String_14007A040& tKey, String_14007A040& tValue);
};
struct Id
{
    unsigned int n0;                            // 0x00
    unsigned int n4;                            // 0x04
    unsigned int n8;                            // 0x08
    unsigned int nC;                            // 0x0c

    __forceinline Id(unsigned int a, unsigned int b, unsigned int c, unsigned int d) : n0(a), n4(b), n8(c), nC(d) {}
};
struct System_14147F2E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual String_14007A040 GetMachineId();
    virtual String_14007A040 GetName();

    String_14007A040 sub_000000014147F2E0(bool bMachine, Store* pStore);
};
__forceinline String_14007A040 MakeId(const String_14007A040& tName)
{
    const unsigned int nSeed = 0xd5b1acb4;
    Hasher tHasher(nSeed);
    tHasher.Add(tName.pData, tName.nSize);
    const Id tId(sub_0000000141478AE0(), sub_0000000141478AE0(), tHasher.Get(), nSeed);
    return sub_0000000141478BA0(reinterpret_cast<const Uuid_141478BA0*>(&tId));
}
__forceinline bool SaveId(Store* p, const String_14007A040& t) { return p->Save(String_14007A040("source_id", 9), t); }
// The name this machine sends under: the system's own, the one that was kept, or a new one. A new one that can't be kept says so.
// 0x000000014147F2E0
String_14007A040 System_14147F2E0::sub_000000014147F2E0(bool bMachine, Store* pStore)
{
    String_14007A040 tId;
    if (!bMachine)
        Move(tId, GetName());
    else
        Move(tId, GetMachineId());
    if (sub_0000000141461DF0(reinterpret_cast<const String_1400357E0&>(tId)))
        tId.Clear();
    if (tId.nSize == 0 && pStore)
        pStore->Load(String_14007A040("source_id", 9), tId);
    if (sub_0000000141461DF0(reinterpret_cast<const String_1400357E0&>(tId)))
        tId.Clear();
    if (tId.nSize == 0)
    {
        const String_14007A040 tName(GetName());
        Move(tId, MakeId(tName));
        if (!pStore || !SaveId(pStore, tId) || pStore->IsTemporary())
            reinterpret_cast<String_1400357E0&>(tId).append("-ephemeral", 10);
    }
    return tId;
}
