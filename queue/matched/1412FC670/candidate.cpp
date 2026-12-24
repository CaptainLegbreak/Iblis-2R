// Removes an entry from the map at +0x2E0 while the listener at +0x20 is held in its begin/end bracket.
struct Listener_00000001412FC670
{
    virtual void Slot0();
    virtual void Begin(int nMode);
    virtual void End();
};

struct Lock_00000001412FC670
{
    Listener_00000001412FC670* pListener;

    explicit Lock_00000001412FC670(Listener_00000001412FC670* pTarget) : pListener(pTarget) { pListener->Begin(0); }
    ~Lock_00000001412FC670() { pListener->End(); }
};

struct HashMap_1412FD340
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) unsigned long long Erase(const unsigned long long& nKey);   // 0x00000001412FD340
};

struct Owner_00000001412FC670
{
    char aUnk0x00[0x20];
    Listener_00000001412FC670* pListener;   // 0x20
    char aUnk0x28[0x2C0];
    HashMap_1412FD340 tEntries;           // 0x2E0

    void Remove(unsigned long long nEntry);
};

// 0x00000001412FC670
void Owner_00000001412FC670::Remove(unsigned long long nEntry)
{
    Lock_00000001412FC670 tLock(pListener);
    tEntries.Erase(nEntry);
}
