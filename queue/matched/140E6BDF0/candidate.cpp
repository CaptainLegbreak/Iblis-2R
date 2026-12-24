// Destroys both owned objects (each one's destructor, then its memory through the installed free hook or the
// default free) and returns the owner.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140E6BDF0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Owned_140E6BDF0
{
    virtual void Destroy(int nFlags);
};

inline void Delete_140E6BDF0(Owned_140E6BDF0* pObject)
{
    if (pObject)
    {
        pObject->Destroy(0);
        Free_140E6BDF0(pObject);
    }
}

struct Owner_140E6BDF0
{
    void* p00;                   // 0x00
    Owned_140E6BDF0* pFirst;     // 0x08
    Owned_140E6BDF0* pSecond;    // 0x10
};

// 0x0000000140E6BDF0
Owner_140E6BDF0* sub_0000000140E6BDF0(Owner_140E6BDF0* pThis)
{
    Delete_140E6BDF0(pThis->pFirst);
    Delete_140E6BDF0(pThis->pSecond);
    return pThis;
}
