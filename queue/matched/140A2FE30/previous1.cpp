// Forwards an item to the renderer, then refreshes its attached resource.
struct Resource_140A2FE30
{
    void* pVtable;
    void* pData;
};

struct Item_140A2FE30
{
    char aPad0[0x18];
    void* pHandle;
    char aPad20[0x8];
    Resource_140A2FE30* pResource;
};

class Renderer_140A2FE30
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
    virtual void Submit(void* pContext, void* pHandle);
};

void sub_0000000140A1EA30(void* pCache, Resource_140A2FE30* pResource);   // 0x0000000140A1EA30

class Owner_140A2FE30
{
public:
    void Draw(void* pContext, Item_140A2FE30* pItem);

    char aPad0[0x10];
    Renderer_140A2FE30* pRenderer;
    char aPad18[0x20];
    void* pCache;
};

// 0x0000000140A2FE30
void Owner_140A2FE30::Draw(void* pContext, Item_140A2FE30* pItem)
{
    if (!pItem)
        return;
    pRenderer->Submit(pContext, pItem->pHandle);
    Resource_140A2FE30* pResource = pItem->pResource;
    if (pResource && pResource->pData)
        sub_0000000140A1EA30(pCache, pResource);
}
