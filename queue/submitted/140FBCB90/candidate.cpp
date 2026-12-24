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

struct View_140F673E0
{
    const char* p;
    unsigned int n;
};
unsigned int sub_0000000140FBBC60(const View_140F673E0* key);   // 0x0000000140FBBC60

struct Key_140FBCB90
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
struct Object_140FB9CE0
{
    bool SetPayload(const void* pValue);   // 0x0000000140FB9CE0
};
struct Class_140FBCB90
{
    char aUnknown00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140FBCB90
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140FBCB90* GetClass();    // 0x28
    char aUnknown08[0x150];
    void* pPayload;                         // 0x158
    unsigned int nPayload;                  // 0x160
    void* pAnnotations;                     // 0x168
    unsigned int nAnnotations;              // 0x170
};

void sub_00000001407F72B0(Object_140FBCB90* pObject, int nFlags);   // 0x00000001407F72B0
// iblis: differs the object is this function's own class; the other units name theirs
void sub_0000000140F80270(RefArray_1407E9A20* pResult, const Key_140FBCB90& tKey);   // 0x0000000140F80270
// iblis: differs the key is this unit's own view of the two fields
void sub_00000001407F65C0(Object_140FBCB90* pObject, void* pProperty, RefArray_1407E9A20* pValue);   // 0x00000001407F65C0
// iblis: differs the object is this function's own class; the other units name theirs
void sub_00000001407EC710(RefCounted_1407E9A20* pItem);   // 0x00000001407EC710
void sub_0000000140F69090(Object_140FBCB90* pObject);   // 0x0000000140F69090
// iblis: differs the object is this function's own class; the other units name theirs

// Releases every object that was collected.
inline void Release_140FBCB90(RefArray_1407E9A20& tItems)
{
    const unsigned int nCount = tItems.nCount;
    if (nCount)
    {
        RefCounted_1407E9A20** ppItem = tItems.pData;
        unsigned long long n = nCount;
        do
        {
            if (*ppItem)
                sub_00000001407EC710(*ppItem);
            ++ppItem;
        } while (--n);
    }
}

// Empties the object's payload and annotation lists: each one's objects are collected first, then the property is set to an empty list
// and the collected objects are released. 0x140F69090 does the rest.
// 0x0000000140FBCB90
void sub_0000000140FBCB90(Object_140FBCB90* pObject)
{
    sub_00000001407F72B0(pObject, 0);
    {
        RefArray_1407E9A20 tItems;
        sub_0000000140F80270(&tItems, Key_140FBCB90{ pObject->pPayload, pObject->nPayload });
        {
            RefArray_1407E9A20 tEmpty;
            reinterpret_cast<Object_140FB9CE0*>(pObject)->SetPayload(&tEmpty);
        }
        Release_140FBCB90(tItems);
    }
    {
        RefArray_1407E9A20 tItems;
        sub_0000000140F80270(&tItems, Key_140FBCB90{ pObject->pAnnotations, pObject->nAnnotations });
        {
            RefArray_1407E9A20 tEmpty;
            static const unsigned int s_nIndex = [] { View_140F673E0 tName; tName.n = 11; tName.p = "Annotations"; return sub_0000000140FBBC60(&tName); }();
            const unsigned int nIndex = s_nIndex;
            sub_00000001407F65C0(pObject, pObject->GetClass()->ppProperties[nIndex], &tEmpty);
        }
        Release_140FBCB90(tItems);
    }
    sub_0000000140F69090(pObject);
}
