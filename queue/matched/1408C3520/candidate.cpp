typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Task_1408C3520
{
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool Update(void* pContext, void* pArg);   // 0x30
};

inline void Delete(Task_1408C3520* pTask)
{
    if (pTask)
    {
        pTask->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pTask, 0);
        else
            sub_0000000140771F10(pTask, 0);
    }
}

struct Entry_1408C3520
{
    void* pKey;                             // 0x00
    Task_1408C3520* pTask;                  // 0x08
};

template <class T> struct Array_1408C3520
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    T* begin() { return pData; }
    T* end() { return pData + nCount; }
};

template <class T> inline void CopyBytes(T& tTo, T& tFrom)
{
    char* pTo = (char*)&tTo;
    char* pFrom = (char*)&tFrom;
    for (unsigned long long k = 0; k < sizeof(T); ++k)
        *pTo++ = *pFrom++;
}

inline void Forget(Array_1408C3520<Entry_1408C3520>& tEntries, Task_1408C3520* pTask)
{
    Entry_1408C3520* const pEnd = tEntries.end();
    for (Entry_1408C3520* p = tEntries.begin(); p != pEnd; ++p)
    {
        if (p->pTask == pTask)
            p->pTask = nullptr;
    }
}

struct Runner_1408C3520
{
    char unk0x00[0x60];
    Array_1408C3520<Task_1408C3520*> tTasks;   // 0x60
    Array_1408C3520<Entry_1408C3520> tNamed;   // 0x70

    void sub_00000001408C3520(void* pContext, void* pArg);
};

// Updates every task; one that returns false is forgotten by name, destroyed and taken out of the list.
// 0x00000001408C3520
void Runner_1408C3520::sub_00000001408C3520(void* pContext, void* pArg)
{
    for (unsigned int i = 0; i < tTasks.nCount; ++i)
    {
        if (!tTasks.pData[i]->Update(pContext, pArg))
        {
            Forget(tNamed, tTasks.pData[i]);
            Delete(tTasks.pData[i]);
            unsigned int nLast = tTasks.nCount - 1;
            tTasks.nCount = nLast;
            if (i-- != nLast)
            {
                CopyBytes(tTasks.pData[i + 1], tTasks.pData[nLast]);
            }
        }
    }
}
