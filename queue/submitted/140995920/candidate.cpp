// Queues one draw item into a stack batch (owner pointer, kind 2, a 16-byte pair) and flushes it through two
// virtual calls on the renderer at +0x20 of the object at +0x08.

struct Pair_140995920
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};

struct Item_140995920
{
    void* pOwner;               // 0x00
    char pad08[0x10 - 0x08];
    unsigned char nKind;        // 0x10
    unsigned char nMode;        // 0x11
    char pad12[0x20 - 0x12];
    Pair_140995920 tPair;       // 0x20
};

struct Batch_140995920
{
    unsigned int nCount;        // 0x00
    char pad04[0x30 - 0x04];
    Item_140995920 aItems[8];   // 0x30
    char aTail[0x1F0 - 0x1B0];  // 0x1B0

    Batch_140995920();   // 0x00000001409560C0
    // iblis: differs the pool constructor of sub_00000001409560C0, seen through this function's view of its items
};

class Renderer_140995920
{
public:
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
    virtual void Submit(Batch_140995920* pBatch);   // slot 0x218
    virtual void Flush();                          // slot 0x220
};

struct Context_140995920
{
    char pad00[0x20];
    Renderer_140995920 tRenderer;   // 0x20
};

struct Owner_140995920
{
    void* p0;                       // 0x00
    Context_140995920* pContext;    // 0x08
};

// 0x0000000140995920
void sub_0000000140995920(Owner_140995920* pThis, void* pItemOwner, const Pair_140995920* pPair)
{ Owner_140995920*& l_pThis = pThis;
    Batch_140995920 tBatch;
    Item_140995920* pItem = &tBatch.aItems[tBatch.nCount++];
    pItem->pOwner = pItemOwner;
    pItem->nKind = 2;
    pItem->tPair = *pPair;
    auto& tMode = pItem->nMode;
    tMode = tMode != 2 ? 1 : 3;
    l_pThis->pContext->tRenderer.Submit(&tBatch);
    l_pThis->pContext->tRenderer.Flush();
}
