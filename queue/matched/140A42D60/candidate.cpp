struct Resource_0000000140A47F50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Target_0000000140A47F50
{
    char pad0[0x98];
    Resource_0000000140A47F50* pFirst;     // 0x98
    char padA0[0x20];
    Resource_0000000140A47F50* pSecond;    // 0xC0
    char padC8[0x28];
    Resource_0000000140A47F50* pThird;     // 0xF0
    char padF8[0x10];
    Resource_0000000140A47F50* pFourth;    // 0x108
};

struct Owner_0000000140A47F50
{
    void ReleaseResources(Target_0000000140A47F50* pTarget);   // 0x0000000140A47F50
};

struct Sink_140A42D60
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Add(Target_0000000140A47F50* pItem);
};

struct Object_140A42D60 : Owner_0000000140A47F50
{
    unsigned char aUnknown00[0x10];
    Sink_140A42D60* pSink;                  // 0x10
};

struct Resources_140A185A0;
void sub_0000000140A185A0(void* pThis, Resources_140A185A0* pResources);   // 0x0000000140A185A0

// Releases the item's four resources, passes the entry at +8 to 0x140A185A0, then adds the item to the sink.
// 0x0000000140A42D60
void sub_0000000140A42D60(Object_140A42D60* pObject, Target_0000000140A47F50* pItem)
{
    if (pItem == nullptr)
        return;
    pObject->ReleaseResources(pItem);
    sub_0000000140A185A0(pObject, (Resources_140A185A0*)((char*)pItem + 8));
    pObject->pSink->Add(pItem);
}
