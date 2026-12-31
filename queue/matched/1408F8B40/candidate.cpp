#include <atomic>
#include <intrin.h>

struct RefCount_14089E520 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void DeleteThis(); long volatile nUses, nWeaks; };
struct Handle_14089E520
{
    void* pObject;
    void* pControl;
    Handle_14089E520& operator=(const Handle_14089E520&);   // 0x0000000140170660
    Handle_14089E520(const Handle_14089E520& tHandle)
    {
        pObject = tHandle.pObject;
        pControl = tHandle.pControl;
        if (RefCount_14089E520* pRep = (RefCount_14089E520*)tHandle.pControl)
        {
            long nCount = pRep->nUses;
            for (;;)
            {
                if (nCount == 0)
                {
                    pObject = nullptr;
                    break;
                }
                long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
                if (nOld == nCount)
                    break;
                nCount = nOld;
            }
        }
    }
    ~Handle_14089E520()
    {
        auto p = (RefCount_14089E520*)pControl;
        if (p && --*(std::atomic<int>*)&p->nUses == 0)
        {
            p->Destroy();
            long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (n - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Body_1408F6BD0;
struct Owner_1408F6BD0;
Body_1408F6BD0* sub_00000001408F6BD0(Owner_1408F6BD0* pOwner, void* pPosition, Handle_14089E520 tValue);   // 0x00000001408F6BD0

struct Element;
Element* sub_00000001408F6B30(Element* pElement, void* pValue);   // 0x00000001408F6B30

struct OwnerArray_1407D2EB0;
struct Shared_1407D2660;
void sub_00000001407D2660(OwnerArray_1407D2EB0* pArray, Shared_1407D2660* const& pValue);   // 0x00000001407D2660
struct List_1409066F0;
struct Table_1409066F0;
List_1409066F0* sub_00000001409066F0(Table_1409066F0* pMap, const int* pKey);   // 0x00000001409066F0

struct SharedList_1408F8B40
{
    Shared_1407D2660** pData;           // 0x00
    unsigned long long nCount;          // 0x08
};

struct Settings_1408F8B40
{
    unsigned char aBytes[20];
};

struct Entry_1408F8B40
{
    char aPad0[0x60];
    char tMap[0xFC - 0x60];             // 0x60
    Settings_1408F8B40 tSettings;       // 0xFC

    List_1409066F0* Under(const int& nKey) { return sub_00000001409066F0((Table_1409066F0*)tMap, &nKey); }
};

// Adds what it is called with to an array.
struct Adder_1408F8B40
{
    OwnerArray_1407D2EB0* pArray;

    void operator()(Shared_1407D2660* const& pShared) const { sub_00000001407D2660(pArray, pShared); }
};
template <class T, class F> inline void ForEach_1408F8B40(T* pFirst, T* pLast, F tCall)
{
    for (; pFirst != pLast; ++pFirst)
        tCall(*pFirst);
}

struct Builder_1408F8B40
{
    Owner_1408F6BD0* pOwner;            // 0x00
    void** ppValue;                     // 0x08
    SharedList_1408F8B40* pShared;      // 0x10
    Settings_1408F8B40* pSettings;      // 0x18

    Entry_1408F8B40* sub_00000001408F8B40(void* pPosition, Handle_14089E520 tHandle);
};

// Inserts a strong copy of the handle into the owner's list, appends the value, adds every shared entry under
// key 10 of the new entry's map and copies the 20-byte settings block into it.
// 0x00000001408F8B40
Entry_1408F8B40* Builder_1408F8B40::sub_00000001408F8B40(void* pPosition, Handle_14089E520 tHandle)
{
    Owner_1408F6BD0* pList = pOwner;
    Body_1408F6BD0* pBody = sub_00000001408F6BD0(pList, pPosition, tHandle);
    void* pValue = *ppValue;
    Entry_1408F8B40* pEntry = (Entry_1408F8B40*)sub_00000001408F6B30((Element*)pBody, pValue);
    Shared_1407D2660** const pFirst = pShared->pData;
    Shared_1407D2660** const pLast = pFirst + pShared->nCount;
    ForEach_1408F8B40(pFirst, pLast, Adder_1408F8B40{ (OwnerArray_1407D2EB0*)pEntry->Under(10) });
    pEntry->tSettings = *pSettings;
    return pEntry;
}
