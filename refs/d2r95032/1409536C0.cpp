#include <atomic>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct EventRef_1409536C0
{
    Shared_0000000140614050* pShared;
    ~EventRef_1409536C0()
    {
        Shared_0000000140614050* p = pShared;
        if (p && p->nRefs-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};
// A connection of a handler to an event.
struct Connection_1409538C0
{
    void* pData;                            // 0x00
    EventRef_1409536C0 tEvent;                   // 0x08

    void Disconnect();   // 0x00000001409538C0
};

// Ends a connection: takes the handler out of its event, then lets go of the event.
// 0x00000001409536C0
void sub_00000001409536C0(Connection_1409538C0* pThis)
{
    pThis->Disconnect();
    sub_000000014061D0E0(reinterpret_cast<SharedRef_0000000140614050*>(&pThis->tEvent), 0);
    pThis->pData = 0;
    pThis->tEvent.~EventRef_1409536C0();
}
