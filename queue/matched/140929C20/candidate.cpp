struct Context_140929C20;

struct Target_140929C20
{
    virtual void Destroy(int);
    virtual bool Call(Context_140929C20** ppContext);
};
// A stored callable: inline, or on the heap when the low bit of its first word is set.
struct Callable_140929C20
{
    unsigned long long nWord;                   // 0x00
    char aStorage[0x20];

    __forceinline Target_140929C20* Target()
    {
        return (*(unsigned char*)&nWord & 1) ? (Target_140929C20*)(nWord & ~1ull) : (Target_140929C20*)this;
    }
};
struct Value_140929C20
{
    int nTag;                                   // 0x00
    void* pValue;                               // 0x08
};
struct Commands_140929C20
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
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Begin(void* pName);            // 0x218
    virtual void End();                         // 0x220
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Bind(int nTag, void* pValue);  // 0x240
};
struct Device_140929C20
{
    char pad00[0x20];
    Commands_140929C20 tCommands;               // 0x20
};
struct Context_140929C20
{
    void* p00;                                  // 0x00
    Device_140929C20* pDevice;                  // 0x08
};
struct Entry_140929C20
{
    char pad[0x18];
};
void sub_0000000140869180(Context_140929C20* pContext, void* pData, Entry_140929C20* pEntry);   // 0x0000000140869180

struct Object_140929C20
{
    void* p00;                                  // 0x00
    Entry_140929C20* pEntries;                  // 0x08
    int nEntry;                                 // 0x10
    void* pData;                                // 0x18
    Value_140929C20* pValues;                   // 0x20
    unsigned long long nValues;                 // 0x28
    char pad30[8];
    Callable_140929C20 tBefore;                 // 0x38
    Callable_140929C20 tAfter;                  // 0x60

    void Run(Context_140929C20** ppContext, void* pName);
};

// Runs the pass: asks its condition, binds its values and draws, then tells its listener.
// 0x0000000140929C20
void Object_140929C20::Run(Context_140929C20** ppContext, void* pName)
{
    if (tBefore.Target() && !tBefore.Target()->Call(ppContext))
        return;
    Context_140929C20* pContext = *ppContext;
    pContext->pDevice->tCommands.Begin(pName);
    Value_140929C20* pEnd = pValues + nValues;
    for (Value_140929C20* p = pValues; p != pEnd; ++p)
    {
        Value_140929C20 t = *p;
        pContext->pDevice->tCommands.Bind(t.nTag, t.pValue);
    }
    sub_0000000140869180(pContext, pData, &pEntries[nEntry]);
    pContext->pDevice->tCommands.End();
    if (tAfter.Target())
        tAfter.Target()->Call(ppContext);
}
