#include <atomic>

struct Control_140591720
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
struct Counted_1405912E0
{
    T* pObject;                             // 0x00
    Control_140591720* pControl;            // 0x08

    Counted_1405912E0(const Counted_1405912E0& tOther)
    {
        Control_140591720* p = tOther.pControl;
        pObject = tOther.pObject;
        pControl = p;
        if (p && !Acquire(p))
            pObject = nullptr;
    }
    ~Counted_1405912E0()
    {
        Control_140591720* p = pControl;
        if (p && p->nStrong-- == 1)
        {
            p->Destroy();
            const int nWeaks = p->nWeak.fetch_sub(1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
    static bool Acquire(Control_140591720* pControl)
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

struct Bytes_1405912E0
{
    void* pUnknown;                         // 0x00
    char* pData;                            // 0x08
};

struct Document_1405912E0;
struct Held_1405912E0
{
    void* pUnknown;                         // 0x00
    char aDocument[0x120];                  // 0x08
    std::atomic<bool> bDone;                   // 0x128
};

struct Object_140591720
{
    const char* szPath;                     // 0x000
    char aUnknown[0x100];                   // 0x008
    Counted_1405912E0<Held_1405912E0> tHeld; // 0x108
    unsigned int nKey;                      // 0x118
};
typedef Counted_1405912E0<Bytes_1405912E0> Weak;

struct Entry_1405912E0
{
    unsigned int nHash;                     // 0x00
    unsigned int nUnknown04;                // 0x04
    char aItems[8];                         // 0x08
};

struct Item_1405A19B0
{
    unsigned int nKey;                      // 0x00
    unsigned long long nOffset;             // 0x08
    unsigned long long nSize;               // 0x10
};
struct Slot_1405912E0
{
    unsigned int nHash;                     // 0x00
    char aUnknown[0xC4];                    // 0x04
    char tItems[0x18];                      // 0xC8
};

void sub_0000000140840C20(int nHash);   // 0x0000000140840C20
__declspec(noalias) void sub_0000000140840450(Entry_1405912E0** ppEntry, unsigned int nHash);
struct EntryRef_1405912E0
{
    Entry_1405912E0* pEntry;                // 0x00
    EntryRef_1405912E0(unsigned int nHash);   // 0x0000000140840450
    ~EntryRef_1405912E0()
    {
        if (pEntry)
            sub_0000000140840C20(pEntry->nHash);
    }
};

struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x40];
};
struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { sub_0000000140069EC0(); }
    void sub_0000000140069EC0();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};

unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590
Slot_1405912E0* sub_00000001405A0E50(void* pMap, const unsigned int* pHash);   // 0x00000001405A0E50
Item_1405A19B0* sub_00000001405A19B0(void* pItems, const unsigned int* pKey);   // 0x00000001405A19B0
bool sub_00000001407C8A30(Object_00000001407C68F0* pObject, void* pData, void* pSize, void* pPath);   // 0x00000001407C8A30
void sub_00000001406E4C00(void* pDocument, Object_00000001407C68F0* pJson, const char* szPath);   // 0x00000001406E4C00
void sub_000000014057C680(void* pDocument);   // 0x000000014057C680
void sub_000000014083FD00(unsigned int nKey, Weak tBytes, void* pItems);   // 0x000000014083FD00

inline unsigned int HashPath_1405912E0(const char* szText, unsigned int nHash)
{
    return *szText
        ? sub_00000001400DD590(szText + 1, (nHash ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193)
        : nHash;
}

// Reads one description file out of the loaded bytes into the object that waits for it, once, then tells its entry.
// 0x00000001405912E0
void sub_00000001405912E0(Object_140591720* pObject, Weak* pWeak)
{
    Entry_1405912E0* pEntry;
    sub_0000000140840450(&pEntry, HashPath_1405912E0(pObject->szPath, 0x811C9DC5));
    void* const pItems = pEntry->aItems;
    if (!pEntry)
        return;
    if (!pObject->tHeld.pObject->bDone)
    {
        Slot_1405912E0* pSlot = sub_00000001405A0E50(nullptr, &pEntry->nHash);
        pSlot->nHash = pEntry->nHash;
        Item_1405A19B0* pItem = sub_00000001405A19B0(pSlot->tItems, &pObject->nKey);
        pItem->nKey = pObject->nKey;
        const char* pBase = pWeak->pObject->pData;
        const unsigned long long nSize = pItem->nSize;
        char* pData = (char*)pBase + pItem->nOffset;
        Counted_1405912E0<Held_1405912E0> tHeld(pObject->tHeld);
        Object_00000001407C68F0 tJson;
        if (sub_00000001407C8A30(&tJson, pData, (void*)nSize, (void*)pObject->szPath))
            sub_00000001406E4C00(tHeld.pObject->aDocument, &tJson, pObject->szPath);
        else
            sub_000000014057C680(tHeld.pObject->aDocument);
        tHeld.pObject->bDone = true;
    }
    sub_000000014083FD00(pObject->nKey, *pWeak, pItems);
    sub_0000000140840C20(pEntry->nHash);
}
