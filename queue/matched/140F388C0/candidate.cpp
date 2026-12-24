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

struct View_140EE30B0
{
    const char* p;
    unsigned int n;
};
unsigned int sub_0000000140F37990(const View_140EE30B0* key);   // 0x0000000140F37990

struct Key_140F388C0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
struct Object_140F35A10
{
    bool SetPayload(const void* pValue);   // 0x0000000140F35A10
};
struct Class_140F388C0
{
    char aUnknown00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140F388C0
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140F388C0* GetClass();    // 0x28
    char aUnknown08[0x150];
    void* pPayload;                         // 0x158
    unsigned int nPayload;                  // 0x160
    void* pAnnotations;                     // 0x168
    unsigned int nAnnotations;              // 0x170
};

void sub_0000000140786190(Object_140F388C0* pObject, int nFlags);   // 0x0000000140786190
// iblis: differs the object is this function's own class; the other units name theirs
void sub_0000000140EFBF40(RefArray_140778900* pResult, const Key_140F388C0& tKey);   // 0x0000000140EFBF40
// iblis: differs the key is this unit's own view of the two fields
void sub_00000001407854A0(Object_140F388C0* pObject, void* pProperty, RefArray_140778900* pValue);   // 0x00000001407854A0
// iblis: differs the object is this function's own class; the other units name theirs
void sub_000000014077B5F0(RefCounted_140778900* pItem);   // 0x000000014077B5F0
void sub_0000000140EE4D60(Object_140F388C0* pObject);   // 0x0000000140EE4D60
// iblis: differs the object is this function's own class; the other units name theirs

// Releases every object that was collected.
inline void Release_140F388C0(RefArray_140778900& tItems)
{
    const unsigned int nCount = tItems.nCount;
    if (nCount)
    {
        RefCounted_140778900** ppItem = tItems.pData;
        unsigned long long n = nCount;
        do
        {
            if (*ppItem)
                sub_000000014077B5F0(*ppItem);
            ++ppItem;
        } while (--n);
    }
}

// Empties the object's payload and annotation lists: each one's objects are collected first, then the property is set to an empty list
// and the collected objects are released. 0x140EE4D60 does the rest.
// 0x0000000140F388C0
void sub_0000000140F388C0(Object_140F388C0* pObject)
{
    sub_0000000140786190(pObject, 0);
    {
        RefArray_140778900 tItems;
        sub_0000000140EFBF40(&tItems, Key_140F388C0{ pObject->pPayload, pObject->nPayload });
        {
            RefArray_140778900 tEmpty;
            reinterpret_cast<Object_140F35A10*>(pObject)->SetPayload(&tEmpty);
        }
        Release_140F388C0(tItems);
    }
    {
        RefArray_140778900 tItems;
        sub_0000000140EFBF40(&tItems, Key_140F388C0{ pObject->pAnnotations, pObject->nAnnotations });
        {
            RefArray_140778900 tEmpty;
            static const unsigned int s_nIndex = [] { View_140EE30B0 tName; tName.n = 11; tName.p = "Annotations"; return sub_0000000140F37990(&tName); }();
            const unsigned int nIndex = s_nIndex;
            sub_00000001407854A0(pObject, pObject->GetClass()->ppProperties[nIndex], &tEmpty);
        }
        Release_140F388C0(tItems);
    }
    sub_0000000140EE4D60(pObject);
}
