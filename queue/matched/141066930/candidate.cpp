union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct IOwned_141066930
{
    virtual void Destroy(bool bFree);
};

// Tagged owner: bit 0 set means the value points at the owned object, clear means the object lives in place.
struct Holder_141066930
{
    Tagged14005F1C0 tTagged;            // 0x00
    char aUnk08[0x20];
    Holder_141066930() { tTagged.nValue = 1; }
    ~Holder_141066930()
    {
        IOwned_141066930* pOwned = tTagged.bHeap ? reinterpret_cast<IOwned_141066930*>(tTagged.nValue & ~1ull) : reinterpret_cast<IOwned_141066930*>(this);
        if (pOwned)
        {
            pOwned->Destroy(false);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Task_141066930
{
    void* pUnk00;                                       // 0x00
    void (*pfnRun)(void* pContext, void* pThird, void* pSecond, int nValue, void* pFirst, Holder_141066930* pResult);   // 0x08
    char aUnk10[0x08];
    char tFirst[0x28];                                  // 0x18
    int nValue;                                         // 0x40
    char aUnk44[0x04];
    char tSecond[0x28];                                 // 0x48
    char tThird[0x28];                                  // 0x70
    void* pContext;                                     // 0x98
};

// Runs the task's callback with its stored arguments and discards the result it produced.
// 0x0000000141066930
void sub_0000000141066930(Task_141066930* pTask)
{
    Holder_141066930 tResult;
    pTask->pfnRun(pTask->pContext, pTask->tThird, pTask->tSecond, pTask->nValue, pTask->tFirst, &tResult);
}
