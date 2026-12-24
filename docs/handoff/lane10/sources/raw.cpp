#include <atomic>

struct Control_140522D90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    std::atomic<int> nStrong;                 // 0x08
    std::atomic<int> nWeak;                   // 0x0C
};

// A counted reference; copying it only succeeds while the object still has an owner.
template <class T>
struct Counted_140522910
{
    T* pObject;                             // 0x00
    Control_140522D90* pControl;            // 0x08

    Counted_140522910(const Counted_140522910& tOther)
    {
        Control_140522D90* p = tOther.pControl;
        pObject = tOther.pObject;
        pControl = p;
        if (p && !Acquire(p))
            pObject = nullptr;
    }
    ~Counted_140522910()
    {
        Control_140522D90* p = pControl;
        if (p && p->nStrong-- == 1)
        {
            p->Destroy();
            const int nWeaks = p->nWeak.fetch_sub(1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
    static bool Acquire(Control_140522D90* pControl)
    {
        int nCount = pControl->nStrong;
        while (nCount)
        {
            if (pControl->nStrong.compare_exchange_weak(nCount, nCount + 1))
                return true;
        }
        return false;
    }
};

struct Bytes_140522910
{
    void* pUnknown;                         // 0x00
    char* pData;                            // 0x08
};

struct Document_140522910;
struct Held_140522910
{
    void* pUnknown;                         // 0x00
    char aDocument[0x120];                  // 0x08
    std::atomic<bool> bDone;                   // 0x128
};

struct Object_140522D90
{
    const char* szPath;                     // 0x000
    char aUnknown[0x100];                   // 0x008
    Counted_140522910<Held_140522910> tHeld; // 0x108
    unsigned int nKey;                      // 0x118
};
typedef Counted_140522910<Bytes_140522910> Weak;

struct Entry_140522910
{
    unsigned int nHash;                     // 0x00
    unsigned int nUnknown04;                // 0x04
    char aItems[8];                         // 0x08
};

struct Item_140533080
{
    unsigned int nKey;                      // 0x00
    unsigned long long nOffset;             // 0x08
    unsigned long long nSize;               // 0x10
};
struct Slot_140522910
{
    unsigned int nHash;                     // 0x00
    char aUnknown[0xC4];                    // 0x04
    char tItems[0x18];                      // 0xC8
};

void sub_00000001407CFAC0(int nHash);   // 0x00000001407CFAC0
__declspec(noalias) void sub_00000001407CF2F0(Entry_140522910** ppEntry, unsigned int nHash);
struct EntryRef_140522910
{
    Entry_140522910* pEntry;                // 0x00
    EntryRef_140522910(unsigned int nHash);   // 0x00000001407CF2F0
    ~EntryRef_140522910()
    {
        if (pEntry)
            sub_00000001407CFAC0(pEntry->nHash);
    }
};

struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x40];
};
struct Object_0000000140755B80
{
    Object_0000000140755B80();   // 0x0000000140063E90
    ~Object_0000000140755B80() { sub_0000000140064970(); }
    void sub_0000000140064970();   // 0x0000000140064970

    char aHead[0x20];                       // 0x00
    Member_0000000140064AF0 tMember;        // 0x20
};

unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
Slot_140522910* sub_0000000140532520(void* pMap, const unsigned int* pHash);   // 0x0000000140532520
Item_140533080* sub_0000000140533080(void* pItems, const unsigned int* pKey);   // 0x0000000140533080
bool sub_0000000140758270(Object_0000000140755B80* pObject, void* pData, void* pSize, void* pPath);   // 0x0000000140758270
void sub_0000000140674FD0(void* pDocument, Object_0000000140755B80* pJson, const char* szPath);   // 0x0000000140674FD0
void sub_000000014050DC70(void* pDocument);   // 0x000000014050DC70
void sub_00000001407CEBA0(unsigned int nKey, Weak tBytes, void* pItems);   // 0x00000001407CEBA0

inline unsigned int HashPath_140522910(const char* szText, unsigned int nHash)
{
    return *szText
        ? sub_00000001400C5D90(szText + 1, (nHash ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193)
        : nHash;
}

// Reads one description file out of the loaded bytes into the object that waits for it, once, then tells its entry.
// 0x0000000140522910
void sub_0000000140522910(Object_140522D90* pObject, Weak* pWeak)
{
    Entry_140522910* pEntry;
    sub_00000001407CF2F0(&pEntry, HashPath_140522910(pObject->szPath, 0x811C9DC5));
    void* const pItems = pEntry->aItems;
    if (!pEntry)
        return;
    if (!pObject->tHeld.pObject->bDone)
    {
        Slot_140522910* pSlot = sub_0000000140532520(nullptr, &pEntry->nHash);
        pSlot->nHash = pEntry->nHash;
        Item_140533080* pItem = sub_0000000140533080(pSlot->tItems, &pObject->nKey);
        pItem->nKey = pObject->nKey;
        const char* pBase = pWeak->pObject->pData;
        const unsigned long long nSize = pItem->nSize;
        char* pData = (char*)pBase + pItem->nOffset;
        Counted_140522910<Held_140522910> tHeld(pObject->tHeld);
        Object_0000000140755B80 tJson;
        if (sub_0000000140758270(&tJson, pData, (void*)nSize, (void*)pObject->szPath))
            sub_0000000140674FD0(tHeld.pObject->aDocument, &tJson, pObject->szPath);
        else
            sub_000000014050DC70(tHeld.pObject->aDocument);
        tHeld.pObject->bDone = true;
    }
    sub_00000001407CEBA0(pObject->nKey, *pWeak, pItems);
    sub_00000001407CFAC0(pEntry->nHash);
}
