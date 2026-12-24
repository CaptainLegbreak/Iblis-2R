typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
inline void Free_140E8ABC0(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

struct First_140E8ABC0
{
    virtual ~First_140E8ABC0();              // 0x00
};
struct Second_140E8ABC0
{
    virtual void Vf00();
    virtual ~Second_140E8ABC0();             // 0x08
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual bool IsIdle();                  // 0x28
};
template <class T> __forceinline void Delete_140E8ABC0(T* pOld)
{
    if (pOld)
    {
        pOld->~T();
        Free_140E8ABC0(pOld);
    }
}
struct Object_140E8AD00;
void sub_0000000140E8AD00(Object_140E8AD00* pThis);   // 0x0000000140E8AD00
struct Event_140E8ABC0
{
    char aUnknown00[0x10];
    int nKind;                              // 0x10
    char aUnknown14[0x14C - 0x14];
    bool bActive;                           // 0x14C
};
struct Object_140E8ABC0
{
    char aUnknown00[0x18];
    First_140E8ABC0* pFirst;                 // 0x18
    Second_140E8ABC0* pSecond;               // 0x20

    void sub_0000000140E8ABC0(const Event_140E8ABC0* pEvent);
};
bool sub_0000000140E8A7C0(Object_140E8ABC0* pObject, const Event_140E8ABC0* pEvent);   // 0x0000000140E8A7C0

// Sets up again for an active event of kind 2, unless its worker is busy, and drops both parts where that fails; any other event drops
// the worker. The test for a second kind is inferred: the original reads the kind into a register, as for more than one test, and both
// of that test's arms come to the same code.
// 0x0000000140E8ABC0
void Object_140E8ABC0::sub_0000000140E8ABC0(const Event_140E8ABC0* pEvent)
{
    const int nKind = pEvent->nKind;
    if (nKind == 2)
    {
        if (pEvent->bActive)
        {
            sub_0000000140E8AD00(reinterpret_cast<Object_140E8AD00*>(this));
            if (pSecond && !pSecond->IsIdle())
                return;
            if (!sub_0000000140E8A7C0(this, pEvent))
            {
                Delete_140E8ABC0(pSecond);
                pSecond = nullptr;
                Delete_140E8ABC0(pFirst);
                pFirst = nullptr;
            }
        }
        else
        {
            Delete_140E8ABC0(pSecond);
            pSecond = nullptr;
        }
    }
    else if (nKind == 1)
    {
        Delete_140E8ABC0(pSecond);
        pSecond = nullptr;
    }
    else
    {
        Delete_140E8ABC0(pSecond);
        pSecond = nullptr;
    }
}
