class Vector_1404AA0D0;
struct ConstIterator_1404AA0D0
{
    Vector_1404AA0D0* pOwner;               // 0x00
    void* pItem;                            // 0x08
};
struct Iterator_1404AA0D0 : ConstIterator_1404AA0D0
{
};
class Vector_1404AA0D0
{
public:
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08

    Iterator_1404AA0D0 begin() { Iterator_1404AA0D0 tIt; tIt.pOwner = this; tIt.pItem = pFirst; return tIt; }
    Iterator_1404AA0D0 end() { Iterator_1404AA0D0 tIt; tIt.pOwner = this; tIt.pItem = pLast; return tIt; }

    Iterator_1404AA0D0 sub_00000001404AA540(ConstIterator_1404AA0D0 tFirst, ConstIterator_1404AA0D0 tLast);   // 0x00000001404AA540
};
struct Deque_00000001404A9FF0;
void sub_00000001404A9FF0(Deque_00000001404A9FF0* pQueue);   // 0x00000001404A9FF0
struct Queue_1404A9E60
{
    void* a[4];

    Queue_1404A9E60() { a[0] = nullptr; a[1] = nullptr; a[2] = nullptr; a[3] = nullptr; }
    ~Queue_1404A9E60() { sub_00000001404A9FF0(reinterpret_cast<Deque_00000001404A9FF0*>(this)); }
    Queue_1404A9E60& operator=(Queue_1404A9E60&& t)
    {
        sub_00000001404A9FF0(reinterpret_cast<Deque_00000001404A9FF0*>(this));
        a[0] = t.a[0];
        a[1] = t.a[1];
        a[2] = t.a[2];
        a[3] = t.a[3];
        return *this;
    }
};
struct Job_1404A9E60
{
    char pad000[0x28];
    void* p28;                              // 0x028
    void* p30;                              // 0x030
    Vector_1404AA0D0 tItems;                // 0x038
    char pad048[0x250 - 0x48];
    Queue_1404A9E60 tQueue;                  // 0x250
    char pad270[0x18];
    bool bAgain;                            // 0x288
    int nState;                             // 0x28C
};
struct Guard_1404A9E60
{
    Job_1404A9E60* pJob;                     // 0x00
    bool bOwned;                            // 0x08
};

// Ends the job this guard started, unless it is to run again: drops its items and what is queued.
// 0x00000001404A9E60
void sub_00000001404A9E60(Guard_1404A9E60* pGuard)
{
    if (!pGuard->bOwned)
        return;
    Job_1404A9E60* pJob = pGuard->pJob;
    if (pJob->nState != 1)
        return;
    if (pJob->bAgain)
    {
        pJob->nState = 1;
        return;
    }
    pJob->p28 = nullptr;
    pJob->p30 = nullptr;
    pJob->tItems.sub_00000001404AA540(pJob->tItems.begin(), pJob->tItems.end());
    pJob->tQueue = Queue_1404A9E60();
    pJob->nState = 0;
}
