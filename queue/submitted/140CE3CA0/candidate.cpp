// iblis: std:c++17
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A55E0();   // 0x00000001400A55E0
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs legacy source spelling; ABI-identical to the verified prototype (its int result is read here)

struct Json_140CE3CA0;

// A key: text and length.
struct Key_140CE3CA0
{
    const char* pText;
    unsigned long long nLength;
};

// A message handler stored in a node, inline or tagged as a pointer.
struct Handler_140CE3CA0
{
    virtual void Slot0();
    virtual void Write(Json_140CE3CA0* pOut);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Node_140CE3CA0
{
    char unk0x00[0x40];
    Tagged14005F1C0 tHandler;               // 0x40: an inline handler, or a pointer tagged with bit 0

    Handler_140CE3CA0* Handler()
    {
        Tagged14005F1C0* p = &tHandler;
        if (p->bHeap)
            p = (Tagged14005F1C0*)(p->nValue & ~1ull);
        return (Handler_140CE3CA0*)p;
    }
};
Node_140CE3CA0* sub_0000000140D10430(Json_140CE3CA0* pJson, Key_140CE3CA0 tKey);   // 0x0000000140D10430

struct Source_140CE3CA0
{
    virtual void Slot0();
    virtual void Refresh();
};

struct Panel_140CE3CA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Store(Json_140CE3CA0* pOut, int nValue);   // +0x20

    char unk0x08[0x10 - 0x08];
    Source_140CE3CA0* pSource;              // 0x10

    void Save(Json_140CE3CA0* pOut);
};

inline int Value_140CE3CA0(Source_140CE3CA0* pSource)
{
    pSource->Refresh();
    return sub_0000000140823E40(pSource);
}

// Saves the panel's value, and the screen resolution as well when the window mode setting is non-zero.
// 0x0000000140CE3CA0
void Panel_140CE3CA0::Save(Json_140CE3CA0* pOut)
{
    if (Source_140CE3CA0* pSource = this->pSource)
        Store(pOut, Value_140CE3CA0(pSource));
    if (sub_0000000140823E40(sub_00000001400A55E0()))
    {
        if (Node_140CE3CA0* pNode = sub_0000000140D10430(pOut, Key_140CE3CA0{ "ScreenResolution", 16 }))
            pNode->Handler()->Write(pOut);
    }
}
