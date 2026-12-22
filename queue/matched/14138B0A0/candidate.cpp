// Removes an entry from the map at +0x2E0 while the listener at +0x20 is held in its begin/end bracket.
struct Listener_000000014138B0A0
{
    virtual void Slot0();
    virtual void Begin(int nMode);
    virtual void End();
};

struct Lock_000000014138B0A0
{
    Listener_000000014138B0A0* pListener;

    explicit Lock_000000014138B0A0(Listener_000000014138B0A0* pTarget) : pListener(pTarget) { pListener->Begin(0); }
    ~Lock_000000014138B0A0() { pListener->End(); }
};

struct HashMap_14138BD70
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) unsigned long long Erase(const unsigned long long& nKey);   // 0x000000014138BD70
};

struct Owner_000000014138B0A0
{
    char aUnk0x00[0x20];
    Listener_000000014138B0A0* pListener;   // 0x20
    char aUnk0x28[0x2B8];
    HashMap_14138BD70 tEntries;           // 0x2E0

    void Remove(unsigned long long nEntry);
};

// 0x000000014138B0A0
void Owner_000000014138B0A0::Remove(unsigned long long nEntry)
{
    Lock_000000014138B0A0 tLock(pListener);
    tEntries.Erase(nEntry);
}
