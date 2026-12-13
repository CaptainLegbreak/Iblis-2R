struct Range_14067BB00
{
    void* pBegin;                       // 0x00
    void* pEnd;                         // 0x08
};

struct UI
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void Show(Range_14067BB00* pRange);
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Object
{
    unsigned char pad0[0x558];
    Range_14067BB00 tRange;             // 0x558
    unsigned char pad568[0x520];        // 0x568
    unsigned char nMode;                // 0xA88
};
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50

// Applies the inverted mode, then shows the object's range when it is set.
// 0x000000014067BB00
void sub_000000014067BB00(Object* pObject)
{
    sub_000000014067BB50(pObject, pObject->nMode == 0);
    if (pObject->tRange.pBegin && pObject->tRange.pEnd && g_0000000141EF6910)
        g_0000000141EF6910->Show(&pObject->tRange);
}
