// Rebuilds the object's annotations: resets it (0x1407F72B0), collects the references named by its key (+0x148,
// +0x150) with 0x140F80270, sets its "Annotations" field (index looked up once) to an empty list, releases each
// collected reference, then finishes with 0x140F69090.
struct RefCounted_1407E9A20;
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
struct RefArray_1407E9A20
{
    RefCounted_1407E9A20** pData;           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    RefArray_1407E9A20() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~RefArray_1407E9A20() { sub_00000001407E9A20(this); }
};

struct View_140F673E0{const char*p;unsigned n;};
unsigned sub_0000000140F7D770(const View_140F673E0* key);   // 0x0000000140F7D770

struct Key_140F7C970
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};

struct Class_140F7F6D0
{
    char pad00[0x30];
    void** ppFields;                        // 0x30
};

struct Object_140F7C970
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Class_140F7F6D0* GetClass();    // 0x28
    char pad08[0x140];
    void* pKey;                             // 0x148
    unsigned int nKey;                      // 0x150
};

void sub_00000001407F72B0(Object_140F7C970* pObject, int nFlags);   // 0x00000001407F72B0
void sub_0000000140F80270(RefArray_1407E9A20* pResult, const Key_140F7C970& tKey);   // 0x0000000140F80270
__declspec(noalias) void sub_00000001407F65C0(Object_140F7C970* pObject, void* pEntry, int* pValue);   // 0x00000001407F65C0
void sub_00000001407EC710(RefCounted_1407E9A20* pItem);   // 0x00000001407EC710
void sub_0000000140F69090(Object_140F7C970* pObject);   // 0x0000000140F69090

// 0x0000000140F7F6D0
void sub_0000000140F7F6D0(Object_140F7C970* pObject)
{
    sub_00000001407F72B0(pObject, 0);
    RefArray_1407E9A20 tItems;
    sub_0000000140F80270(&tItems, Key_140F7C970{ pObject->pKey, pObject->nKey });
    {
        RefArray_1407E9A20 tEmpty;
        static unsigned s_nIndex = [] { View_140F673E0 tName; tName.n = 11; tName.p = "Annotations"; return sub_0000000140F7D770(&tName); }();
        unsigned nIndex = s_nIndex;
        sub_00000001407F65C0(pObject, pObject->GetClass()->ppFields[nIndex], (int*)&tEmpty);
    }
    unsigned int nCount = tItems.nCount;
    if (nCount)
    {
        RefCounted_1407E9A20** pItem = tItems.pData;
        unsigned long long n = nCount;
        do
        {
            if (*pItem)
                sub_00000001407EC710(*pItem);
            ++pItem;
        } while (--n);
    }
    sub_0000000140F69090(pObject);
}
