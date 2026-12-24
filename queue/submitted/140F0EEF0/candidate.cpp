typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
inline void Free_140F0EEF0(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

struct First_140F0EEF0
{
    virtual ~First_140F0EEF0();              // 0x00
};
struct Second_140F0EEF0
{
    virtual void Vf00();
    virtual ~Second_140F0EEF0();             // 0x08
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual bool IsIdle();                  // 0x28
};
template <class T> __forceinline void Delete_140F0EEF0(T* pOld)
{
    if (pOld)
    {
        pOld->~T();
        Free_140F0EEF0(pOld);
    }
}
struct Object_140F0F030;
void sub_0000000140F0F030(Object_140F0F030* pThis);   // 0x0000000140F0F030
struct Event_140F0EEF0
{
    char aUnknown00[0x10];
    int nKind;                              // 0x10
    char aUnknown14[0x14C - 0x14];
    bool bActive;                           // 0x14C
};
struct Object_140F0EEF0
{
    char aUnknown00[0x18];
    First_140F0EEF0* pFirst;                 // 0x18
    Second_140F0EEF0* pSecond;               // 0x20

    void sub_0000000140F0EEF0(const Event_140F0EEF0* pEvent);
};
bool sub_0000000140F0EAF0(Object_140F0EEF0* pObject, const Event_140F0EEF0* pEvent);   // 0x0000000140F0EAF0

// Sets up again for an active event of kind 2, unless its worker is busy, and drops both parts where that fails; any other event drops
// the worker. The test for a second kind is inferred: the original reads the kind into a register, as for more than one test, and both
// of that test's arms come to the same code.
// 0x0000000140F0EEF0
void Object_140F0EEF0::sub_0000000140F0EEF0(const Event_140F0EEF0* pEvent)
{
    const int nKind = pEvent->nKind;
    if (nKind == 2)
    {
        if (pEvent->bActive)
        {
            sub_0000000140F0F030(reinterpret_cast<Object_140F0F030*>(this));
            if (pSecond && !pSecond->IsIdle())
                return;
            if (!sub_0000000140F0EAF0(this, pEvent))
            {
                Delete_140F0EEF0(pSecond);
                pSecond = nullptr;
                Delete_140F0EEF0(pFirst);
                pFirst = nullptr;
            }
        }
        else
        {
            Delete_140F0EEF0(pSecond);
            pSecond = nullptr;
        }
    }
    else if (nKind == 1)
    {
        Delete_140F0EEF0(pSecond);
        pSecond = nullptr;
    }
    else
    {
        Delete_140F0EEF0(pSecond);
        pSecond = nullptr;
    }
}
