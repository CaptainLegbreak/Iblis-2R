// iblis: std:c++17
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140094CE0();   // 0x0000000140094CE0
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs legacy source spelling; ABI-identical to the verified prototype (its int result is read here)

struct Json_140C632E0;

// A key: text and length.
struct Key_140C632E0
{
    const char* pText;
    unsigned long long nLength;
};

// A message handler stored in a node, inline or tagged as a pointer.
struct Handler_140C632E0
{
    virtual void Slot0();
    virtual void Write(Json_140C632E0* pOut);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Node_140C632E0
{
    char unk0x00[0x40];
    Tagged14005F1C0 tHandler;               // 0x40: an inline handler, or a pointer tagged with bit 0

    Handler_140C632E0* Handler()
    {
        Tagged14005F1C0* p = &tHandler;
        if (p->bHeap)
            p = (Tagged14005F1C0*)(p->nValue & ~1ull);
        return (Handler_140C632E0*)p;
    }
};
Node_140C632E0* sub_0000000140C8DA70(Json_140C632E0* pJson, Key_140C632E0 tKey);   // 0x0000000140C8DA70

struct Source_140C632E0
{
    virtual void Slot0();
    virtual void Refresh();
};

struct Panel_140C632E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Store(Json_140C632E0* pOut, int nValue);   // +0x20

    char unk0x08[0x10 - 0x08];
    Source_140C632E0* pSource;              // 0x10

    void Save(Json_140C632E0* pOut);
};

inline int Value_140C632E0(Source_140C632E0* pSource)
{
    pSource->Refresh();
    return sub_00000001407B2D20(pSource);
}

// Saves the panel's value, and the screen resolution as well when the window mode setting is non-zero.
// 0x0000000140C632E0
void Panel_140C632E0::Save(Json_140C632E0* pOut)
{
    if (Source_140C632E0* pSource = this->pSource)
        Store(pOut, Value_140C632E0(pSource));
    if (sub_00000001407B2D20(sub_0000000140094CE0()))
    {
        if (Node_140C632E0* pNode = sub_0000000140C8DA70(pOut, Key_140C632E0{ "ScreenResolution", 16 }))
            pNode->Handler()->Write(pOut);
    }
}
