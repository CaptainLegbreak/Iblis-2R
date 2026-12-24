// Forwards an item to the renderer, then refreshes its attached resource.
struct Resource_1409BC690
{
    void* pVtable;
    void* pData;
};

struct Item_1409BC690
{
    char aPad0[0x18];
    void* pHandle;
    char aPad20[0x8];
    Resource_1409BC690* pResource;
};

class Renderer_1409BC690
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
    virtual void Submit(void* pContext, void* pHandle);
};

void sub_00000001409ABE20(void* pCache, Resource_1409BC690* pResource);   // 0x00000001409ABE20

class Owner_1409BC690
{
public:
    void Draw(void* pContext, Item_1409BC690* pItem);

    char aPad0[0x30];
    Renderer_1409BC690* pRenderer;
    char aPad38[0x20];
    void* pCache;
};

// 0x00000001409BC690
void Owner_1409BC690::Draw(void* pContext, Item_1409BC690* pItem)
{
    if (!pItem)
        return;
    pRenderer->Submit(pContext, pItem->pHandle);
    Resource_1409BC690* pResource = pItem->pResource;
    if (pResource && pResource->pData)
        sub_00000001409ABE20(pCache, pResource);
}
