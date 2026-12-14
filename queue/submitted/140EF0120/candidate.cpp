// Destroys both owned objects (each one's destructor, then its memory through the installed free hook or the
// default free) and returns the owner.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140EF0120(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Owned_140EF0120
{
    virtual void Destroy(int nFlags);
};

inline void Delete_140EF0120(Owned_140EF0120* pObject)
{
    if (pObject)
    {
        pObject->Destroy(0);
        Free_140EF0120(pObject);
    }
}

struct Owner_140EF0120
{
    void* p00;                   // 0x00
    Owned_140EF0120* pFirst;     // 0x08
    Owned_140EF0120* pSecond;    // 0x10
};

// 0x0000000140EF0120
Owner_140EF0120* sub_0000000140EF0120(Owner_140EF0120* pThis)
{
    Delete_140EF0120(pThis->pFirst);
    Delete_140EF0120(pThis->pSecond);
    return pThis;
}
