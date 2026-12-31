// iblis: std:c++17
// 0x000000014077B740  reports a change of one reflected property: unless notifications are off, runs the property's
// two validation callbacks (stopping when one refuses) and tells every listener with event 3.

template <class T> struct Ptr
{
    T* p;
    Ptr() = default;
    Ptr(T* pValue) : p(pValue) {}
    T* operator->() const { return p; }
    operator bool() const { return p != nullptr; }
};
struct Callable1_14077B740
{
    long long nThisOffset;                              // 0x00
    bool (*pfnCall)(void* pThis);                       // 0x08
};

struct Callable2_14077B740
{
    long long nThisOffset;                              // 0x00
    bool (*pfnCall)(void* pThis, void* pField);         // 0x08
};

struct Accessor_14077B740
{
    void* pUnknown00;                                   // 0x00
    Callable1_14077B740 tAfter;                         // 0x08
    Callable2_14077B740 tBefore;                        // 0x18
};

struct Property_14077B740
{
    char aUnknown00[0x10];
    unsigned int nOffset;                               // 0x10
    Accessor_14077B740* pAccessor;                      // 0x18
};

struct PropertyTable_14077B740
{
    char aUnknown00[0x30];
    Property_14077B740** ppProperties;                  // 0x30
};

struct TypeInfo_14077B740
{
    char aUnknown00[0x10];
    PropertyTable_14077B740** ppTable;                  // 0x10
};

struct Object_14077B740;

struct Listener_14077B740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnPropertyEvent(Object_14077B740* pObject, Property_14077B740* pProperty, int nEvent);
};

struct ListenerList_14077B740
{
    char aUnknown00[0x70];
    Listener_14077B740** ppListeners;                   // 0x70
    unsigned int nListeners;                            // 0x78
    bool Any() const { if (nListeners) return true; return false; }
    int AnyInt() const { return (int)nListeners; }
    bool Empty() const { return nListeners ? false : true; }
    const unsigned int* Ptr() const { return &nListeners; }
};

inline unsigned int Zero(const ListenerList_14077B740* p) { return 0; }
struct Object_14077B740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual TypeInfo_14077B740* GetTypeInfo();
    char aUnknown08[0x0C];
    unsigned short nFlags0 : 5;                             // 0x14
    unsigned short bSilent : 1;
    char aUnknown18[0x40 - 0x18];
    union { ListenerList_14077B740* pListeners; Ptr<ListenerList_14077B740> tListeners; };                 // 0x40

    void NotifyPropertyChanged(unsigned int nProperty);
};

// 0x000000014077B740
void Object_14077B740::NotifyPropertyChanged(unsigned int nProperty)
{
    if (static_cast<unsigned char>(bSilent))
        return;
    Property_14077B740* pProperty = (*GetTypeInfo()->ppTable)->ppProperties[nProperty];
    const Ptr<Accessor_14077B740> pAccessor(pProperty->pAccessor);
    void* pField = (char*)this + pProperty->nOffset;
    if (pAccessor->tBefore.nThisOffset || pAccessor->tBefore.pfnCall)
    {
        if (!pAccessor->tBefore.pfnCall((char*)this + pAccessor->tBefore.nThisOffset, pField))
            return;
    }
    if (pAccessor->tAfter.nThisOffset || pAccessor->tAfter.pfnCall)
    {
        if (!pAccessor->tAfter.pfnCall((char*)this + pAccessor->tAfter.nThisOffset))
            return;
    }
    ListenerList_14077B740* pList = pListeners;
    if (pList && pList->nListeners)
    {
        for (unsigned int i = 0; i < pList->nListeners; ++i)
            pList->ppListeners[i]->OnPropertyEvent(this, pProperty, 3);
    }
}
