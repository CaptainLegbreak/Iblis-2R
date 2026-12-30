#include <intrin.h>
#include <atomic>
struct __declspec(novtable) RefObject_140786530
{
    virtual void Slot0(int n);              // 0x00
    virtual void Destroy();                 // 0x08
    std::atomic<int> nRefs;                 // 0x08
};
__forceinline void AddRef_140786530(RefObject_140786530* p) { if (p) ++p->nRefs; }
__forceinline void Release_140786530(RefObject_140786530* p) { if (p && p->nRefs-- == 1) p->Destroy(); }
struct Ref_140786530
{
    RefObject_140786530* p;
    __forceinline RefObject_140786530* Get() const { return p; }
    __forceinline operator RefObject_140786530*() const { return p; }

    __forceinline Ref_140786530() : p(nullptr) {}
    __forceinline ~Ref_140786530() { Release_140786530(p); }
    __forceinline bool operator==(const Ref_140786530& t) const { return p == t.p; }
    __forceinline void Take(RefObject_140786530* pNew)
    {
        AddRef_140786530(pNew);
        RefObject_140786530* const pOld = p;
        p = pNew;
        Release_140786530(pOld);
    }
    __forceinline void Clear()
    {
        RefObject_140786530* const pOld = p;
        if (pOld)
        {
            p = nullptr;
            Release_140786530(pOld);
        }
    }
    __forceinline void operator=(const Ref_140786530& t)
    {
        RefObject_140786530* const pNew = t.p;
        if (pNew != p)
        {
            AddRef_140786530(pNew);
            RefObject_140786530* const pOld = p;
            p = pNew;
            Release_140786530(pOld);
        }
    }
};

struct RefArray_140778900
{
    Ref_140786530* pData;                           // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
struct List_140786530 : RefArray_140778900
{
    __forceinline List_140786530() { pData = nullptr; nSize = 0; nCapacity = 0; }
    __forceinline ~List_140786530() { sub_0000000140778900(this); }
    __forceinline bool operator==(const List_140786530& t) const
    {
        if (nSize != t.nSize)
            return false;
        for (unsigned int i = 0; i < nSize; ++i)
        {
            if (!(t.pData[i] == pData[i]))
                return false;
        }
        return true;
    }
};
struct Type_140786530
{
    unsigned int nKind : 31;
    unsigned int bList : 1;

    __forceinline bool IsList() const { return bList; }
};
struct Field_140786530
{
    char aUnknown00[0x8];
    Type_140786530 tType;                           // 0x08
    int n0C;
    unsigned int nOffset;                   // 0x10

    template <class T> __forceinline T* At(void* p) const { return reinterpret_cast<T*>(static_cast<char*>(p) + nOffset); }
};
struct Field_140786530;
template <class T>
struct Array_140786530
{
    __forceinline unsigned int Size() const { return nSize; }
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08

    __forceinline T& operator[](unsigned long long i) const { return pData[i]; }
};
struct Fields_140786530
{
    char aUnknown00[0x30];
    Array_140786530<Field_140786530*> tFields;       // 0x30
};
struct Class_140786530
{
    char aUnknown00[0x10];
    union { Fields_140786530** ppFields; Array_140786530<Fields_140786530*> tKinds; };                    // 0x10
    __forceinline Fields_140786530* const& Get() const { return *ppFields; }
};
struct Object_140EF8280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Class_140786530* GetClass();            // 0x20
    virtual Fields_140786530* GetFields();          // 0x28

    template <class T> __forceinline T* At(unsigned int i)
    {
        const Field_140786530* const pField = GetFields()->tFields[i];
        return pField->At<T>(this);
    }
};
void sub_00000001407854A0(Object_140EF8280* pObject, void* pField, int* pValue);   // 0x00000001407854A0

__forceinline bool Same_140786530(const List_140786530& a, const List_140786530& b) { return a == b; }
__forceinline bool Same_140786530(const Ref_140786530& a, const Ref_140786530& b)
{
    return a.p == b.p;
}
__forceinline bool IsOther(const List_140786530* p, const List_140786530& t) { return p && !(*p == t); }
__forceinline bool IsOther(const Ref_140786530* p, const Ref_140786530& t)
{
    RefObject_140786530* const pThat = t.p;
    return p && pThat != p->p;
}
template <class T>
__forceinline void Clear_140786530(Object_140EF8280* pObject, unsigned int i, Field_140786530* pField)
{
    T tEmpty;
    if (IsOther(pObject->At<T>(i), tEmpty))
        sub_00000001407854A0(pObject, pField, reinterpret_cast<int*>(&tEmpty));
}
template <>
__forceinline void Clear_140786530<Ref_140786530>(Object_140EF8280* pObject, unsigned int i, Field_140786530* pField)
{
    RefObject_140786530* pEmpty = nullptr;
    const Ref_140786530* const pValue = pObject->At<Ref_140786530>(i);
    RefObject_140786530* const p = pEmpty;
    if (pValue && p != pValue->p)
    {
        sub_00000001407854A0(pObject, pField, reinterpret_cast<int*>(&pEmpty));
        Release_140786530(pEmpty);
    }
    else
        Release_140786530(p);
}
// Sets every field that refers to other objects to nothing.
// 0x0000000140786530
void sub_0000000140786530(Object_140EF8280* pObject)
{
    const Fields_140786530* const pFields = pObject->GetClass()->tKinds[0];
    const unsigned int nFields = pFields->tFields.Size();
    Field_140786530** const ppFields = pFields->tFields.pData;
    for (unsigned int i = 0; i < nFields; ++i)
    {
        Field_140786530* const pField = ppFields[i];
        if (pField->tType.nKind == 0x13)
        {
            if (pField->tType.IsList())
                Clear_140786530<List_140786530>(pObject, i, pField);
            else
                Clear_140786530<Ref_140786530>(pObject, i, pField);
        }
    }
}
