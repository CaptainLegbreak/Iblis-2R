extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct First_140A5DD90
{
    void* p00;                              // 0x00
    void* pValue;                           // 0x08

    First_140A5DD90* Get() { return pValue ? this : nullptr; }
};

struct Second_140A5DD90
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* pValue;                           // 0x10

    Second_140A5DD90* Get() { return pValue ? this : nullptr; }
};

struct Entry_140A5DD90
{
    char unk0x00[0x68];
    char tBody[0x38];                       // 0x68
    First_140A5DD90 tFirst;                 // 0xA0
    char unk0xB0[0xC8 - 0xB0];
    Second_140A5DD90 tSecond;               // 0xC8
    char unk0xE0[0x110 - 0xE0];
};

struct Object_140A5DD90
{
    char unk0x00[0x38];
    void* hEvent;                           // 0x38
    char unk0x40[0xA0 - 0x40];
    unsigned int nCurrent;                  // 0xA0
    Entry_140A5DD90 aEntries[1];            // 0xA8
};

struct View_140A5DD90
{
    Entry_140A5DD90* pEntry;                // 0x00
    void* pBody;                            // 0x08
    void* pFirst;                           // 0x10, null when the entry has none
    void* pSecond;                          // 0x18, null when the entry has none

    View_140A5DD90(Entry_140A5DD90* pEntryIn)
        : pEntry(pEntryIn), pBody(pEntryIn->tBody), pFirst(GetFirst(pEntryIn)), pSecond(GetSecond(pEntryIn))
    {
    }

    static void* GetFirst(Entry_140A5DD90* p)
    {
        void* pResult = nullptr;
        if (!(p->tFirst.pValue)) return pResult;
        pResult = &p->tFirst;
        return pResult;
    }

    static void* GetSecond(Entry_140A5DD90* p)
    {
        void* pResult = nullptr;
        if (!(p->tSecond.pValue)) return pResult;
        pResult = &p->tSecond;
        return pResult;
    }
};

struct Reader_140A5DD90
{
    View_140A5DD90 GetCurrent(Object_140A5DD90* pObject);
};

// Waits up to a second on the object's event, then describes its current entry.
// 0x0000000140A5DD90
View_140A5DD90 Reader_140A5DD90::GetCurrent(Object_140A5DD90* pObject)
{
    if (pObject->hEvent)
        WaitForSingleObjectEx(pObject->hEvent, 1000, 1);
    return View_140A5DD90(&pObject->aEntries[pObject->nCurrent]);
}
