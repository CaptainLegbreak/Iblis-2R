// Adds an entry to the list at +0x2E0 while the listener at +0x20 is held in its begin/end bracket.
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

struct List_000000014138B0A0
{
    void sub_000000014138BD70(void* const& pEntry);   // 0x000000014138BD70
};

struct Owner_000000014138B0A0
{
    char aUnk0x00[0x20];
    Listener_000000014138B0A0* pListener;   // 0x20
    char aUnk0x28[0x2B8];
    List_000000014138B0A0 tList;            // 0x2E0

    void Add(void* pEntry);
};

// 0x000000014138B0A0
void Owner_000000014138B0A0::Add(void* pEntry)
{
    Lock_000000014138B0A0 tLock(pListener);
    tList.sub_000000014138BD70(pEntry);
}
