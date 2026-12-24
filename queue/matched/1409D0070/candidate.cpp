struct Resource_00000001409D5260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Target_00000001409D5260
{
    char pad0[0x98];
    Resource_00000001409D5260* pFirst;     // 0x98
    char padA0[0x20];
    Resource_00000001409D5260* pSecond;    // 0xC0
    char padC8[0x28];
    Resource_00000001409D5260* pThird;     // 0xF0
    char padF8[0x10];
    Resource_00000001409D5260* pFourth;    // 0x108
};

struct Owner_00000001409D5260
{
    void ReleaseResources(Target_00000001409D5260* pTarget);   // 0x00000001409D5260
};

struct Sink_1409D0070
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Add(Target_00000001409D5260* pItem);
};

struct Object_1409D0070 : Owner_00000001409D5260
{
    unsigned char aUnknown00[0x10];
    Sink_1409D0070* pSink;                  // 0x10
};

struct Resources_1409A5990;
void sub_00000001409A5990(void* pThis, Resources_1409A5990* pResources);   // 0x00000001409A5990

// Releases the item's four resources, passes the entry at +8 to 0x1409A5990, then adds the item to the sink.
// 0x00000001409D0070
void sub_00000001409D0070(Object_1409D0070* pObject, Target_00000001409D5260* pItem)
{
    if (pItem == nullptr)
        return;
    pObject->ReleaseResources(pItem);
    sub_00000001409A5990(pObject, (Resources_1409A5990*)((char*)pItem + 8));
    pObject->pSink->Add(pItem);
}
