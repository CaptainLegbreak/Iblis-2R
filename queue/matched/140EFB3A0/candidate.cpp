// Rebuilds the object's annotations: resets it (0x140786190), collects the references named by its key (+0x148,
// +0x150) with 0x140EFBF40, sets its "Annotations" field (index looked up once) to an empty list, releases each
// collected reference, then finishes with 0x140EE4D60.
struct RefCounted_140778900;
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
struct RefArray_140778900
{
    RefCounted_140778900** pData;           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    RefArray_140778900() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~RefArray_140778900() { sub_0000000140778900(this); }
};

struct View_140EE30B0{const char*p;unsigned n;};
unsigned sub_0000000140EF9440(const View_140EE30B0* key);   // 0x0000000140EF9440

struct Key_140EF8640
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};

struct Class_140EFB3A0
{
    char pad00[0x30];
    void** ppFields;                        // 0x30
};

struct Object_140EF8640
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Class_140EFB3A0* GetClass();    // 0x28
    char pad08[0x140];
    void* pKey;                             // 0x148
    unsigned int nKey;                      // 0x150
};

void sub_0000000140786190(Object_140EF8640* pObject, int nFlags);   // 0x0000000140786190
void sub_0000000140EFBF40(RefArray_140778900* pResult, const Key_140EF8640& tKey);   // 0x0000000140EFBF40
__declspec(noalias) void sub_00000001407854A0(Object_140EF8640* pObject, void* pEntry, int* pValue);   // 0x00000001407854A0
void sub_000000014077B5F0(RefCounted_140778900* pItem);   // 0x000000014077B5F0
void sub_0000000140EE4D60(Object_140EF8640* pObject);   // 0x0000000140EE4D60

// 0x0000000140EFB3A0
void sub_0000000140EFB3A0(Object_140EF8640* pObject)
{
    sub_0000000140786190(pObject, 0);
    RefArray_140778900 tItems;
    sub_0000000140EFBF40(&tItems, Key_140EF8640{ pObject->pKey, pObject->nKey });
    {
        RefArray_140778900 tEmpty;
        static unsigned s_nIndex = [] { View_140EE30B0 tName; tName.n = 11; tName.p = "Annotations"; return sub_0000000140EF9440(&tName); }();
        unsigned nIndex = s_nIndex;
        sub_00000001407854A0(pObject, pObject->GetClass()->ppFields[nIndex], (int*)&tEmpty);
    }
    unsigned int nCount = tItems.nCount;
    if (nCount)
    {
        RefCounted_140778900** pItem = tItems.pData;
        unsigned long long n = nCount;
        do
        {
            if (*pItem)
                sub_000000014077B5F0(*pItem);
            ++pItem;
        } while (--n);
    }
    sub_0000000140EE4D60(pObject);
}
