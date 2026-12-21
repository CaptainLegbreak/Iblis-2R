// 0x00000001407EC860  reports a change of one reflected property: unless notifications are off, runs the property's
// two validation callbacks (stopping when one refuses) and tells every listener with event 3.

struct Callable1_1407EC860
{
    long long nThisOffset;                              // 0x00
    bool (*pfnCall)(void* pThis);                       // 0x08
};

struct Callable2_1407EC860
{
    long long nThisOffset;                              // 0x00
    bool (*pfnCall)(void* pThis, void* pField);         // 0x08
};

struct Accessor_1407EC860
{
    void* pUnknown00;                                   // 0x00
    Callable1_1407EC860 tAfter;                         // 0x08
    Callable2_1407EC860 tBefore;                        // 0x18
};

struct Property_1407EC860
{
    char aUnknown00[0x10];
    unsigned int nOffset;                               // 0x10
    Accessor_1407EC860* pAccessor;                      // 0x18
};

struct PropertyTable_1407EC860
{
    char aUnknown00[0x30];
    Property_1407EC860** ppProperties;                  // 0x30
};

struct TypeInfo_1407EC860
{
    char aUnknown00[0x10];
    PropertyTable_1407EC860** ppTable;                  // 0x10
};

struct Object_1407EC860;

struct Listener_1407EC860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnPropertyEvent(Object_1407EC860* pObject, Property_1407EC860* pProperty, int nEvent);
};

struct ListenerList_1407EC860
{
    char aUnknown00[0x70];
    Listener_1407EC860** ppListeners;                   // 0x70
    unsigned int nListeners;                            // 0x78
};

struct Object_1407EC860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual TypeInfo_1407EC860* GetTypeInfo();
    char aUnknown08[0x0C];
    unsigned char nFlags;                               // 0x14
    char aUnknown15[0x40 - 0x15];
    ListenerList_1407EC860* pListeners;                 // 0x40

    void NotifyPropertyChanged(unsigned int nProperty);
};

// 0x00000001407EC860
void Object_1407EC860::NotifyPropertyChanged(unsigned int nProperty)
{
    bool bSilent = (nFlags >> 5) & 1;
    if (bSilent)
        return;
    Property_1407EC860* pProperty = (*GetTypeInfo()->ppTable)->ppProperties[nProperty];
    Accessor_1407EC860* pAccessor = pProperty->pAccessor;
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
    ListenerList_1407EC860* pList = pListeners;
    if (pList && pList->nListeners)
    {
        for (unsigned int i = 0; i < pList->nListeners; ++i)
            pList->ppListeners[i]->OnPropertyEvent(this, pProperty, 3);
    }
}
