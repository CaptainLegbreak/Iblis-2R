// iblis: std:c++17
#include <new>
#include <type_traits>

class Heap_140156FF0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_00000001405FEA90(void* pThis);   // 0x00000001405FEA90
// iblis: differs the base Widget_1405FEA90 destructor, called here as a plain function on the object

struct WidgetType
{
    char aUnk00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget_1401A1F20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* type();             // 0x58
    char aUnk08[0xDC4 - 0x08];
    int nSelectedTab;                       // 0xDC4
};
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001405F8B00();   // 0x00000001405F8B00
// iblis: differs its result, the tab bar's type, is used here

struct Vector_1401A1F20
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the storage is not owned
    ~Vector_1401A1F20()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// An optional value: raw storage and a flag. Assigning a plain value goes through a temporary, which keeps a stack slot.
template<class T>
struct optional_1401A1F20
{
    typename std::aligned_storage<sizeof(T), alignof(T)>::type val;   // 0x00
    bool engaged;                           // 0x04

    optional_1401A1F20() : engaged(false) {}
    optional_1401A1F20(const T& tValue) : engaged(true) { new (&val) T(tValue); }
    T* get() { return reinterpret_cast<T*>(&val); }
    optional_1401A1F20& operator=(optional_1401A1F20&& tOther)
    {
        if (tOther.engaged)
        {
            if (engaged)
                *get() = static_cast<T&&>(*tOther.get());
            else
            {
                new (&val) T(static_cast<T&&>(*tOther.get()));
                engaged = true;
            }
        }
        else
            engaged = false;
        return *this;
    }
};
extern optional_1401A1F20<int> g_0000000141D25928;   // 0x0000000141D25928
extern const char g_00000001416345C8[];   // 0x00000001416345C8

struct Base_1401A1F20
{
    const void* pVtbl;                      // 0x000
    char aUnk008[0x51 - 0x08];
    bool bLoaded;                           // 0x051
    char aUnk052[0x170 - 0x52];
    ~Base_1401A1F20() { sub_00000001405FEA90(this); }
};

// Finds a descendant by name and returns it only if it is a tab bar.
inline Widget_1401A1F20* FindTabs_1401A1F20(void* pRoot, const char* szName)
{
    Widget_1401A1F20* pChild = (Widget_1401A1F20*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)pRoot), szName));
    if (pChild)
    {
        WidgetType* pExpected = sub_00000001405F8B00();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

struct Object_1401A1F20 : Base_1401A1F20
{
    Vector_1401A1F20 tFirst;                // 0x170
    char aUnk188[0x198 - 0x188];
    Vector_1401A1F20 tSecond;               // 0x198
    char aUnk1B0[0x1C0 - 0x1B0];
    ~Object_1401A1F20()
    {
        pVtbl = g_00000001416345C8;
        if (bLoaded)
        {
            if (Widget_1401A1F20* pTabs = FindTabs_1401A1F20(this, "tabs"))
                g_0000000141D25928 = pTabs->nSelectedTab;
        }
    }
};

// Scalar deleting destructor (compiler-made in the original): remembers the open tab, frees the two vectors, runs the base destructor,
// then frees when bit 0 of the flags is set, through the sized delete when bit 2 is set.
// 0x00000001401A1F20
void* sub_00000001401A1F20(Object_1401A1F20* pObject, unsigned int nFlags)
{
    pObject->~Object_1401A1F20();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140156FF0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x1C0);
    }
    return pObject;
}
