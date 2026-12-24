struct Widget_140C720D0;
struct Panel_140C720D0;

struct Sink_140C720D0
{
    virtual void slot0() = 0;  virtual void slot1() = 0;  virtual void slot2() = 0;  virtual void slot3() = 0;
    virtual void slot4() = 0;  virtual void slot5() = 0;  virtual void slot6() = 0;  virtual void slot7() = 0;
    virtual void slot8() = 0;  virtual void slot9() = 0;  virtual void slot10() = 0; virtual void slot11() = 0;
    virtual void slot12() = 0; virtual void slot13() = 0; virtual void slot14() = 0; virtual void slot15() = 0;
    virtual void slot16() = 0; virtual void slot17() = 0; virtual void slot18() = 0;
    virtual void Notify(unsigned long long nValue) = 0;   // slot 19 (0x98)
};

#pragma pack(push, 1)
struct SinkData_140C720D0
{
    unsigned char aUnknown[0x544];
    unsigned long long nValue;              // 0x544
};
#pragma pack(pop)

struct Target_140C720D0
{
    unsigned char aUnknown[0x880];
    Sink_140C720D0* pSink;                  // 0x880
};

struct Owner_140C720D0
{
    unsigned char aUnknown[0x208];
    int nMode;                              // 0x208
    unsigned char aPad[0x220 - 0x20C];
    Target_140C720D0* pFirst;               // 0x220
    Target_140C720D0* pSecond;              // 0x228
};

struct Widget
{
    unsigned char aUnknown[0x178];
    Owner_140C720D0* pOwner;                // 0x178
};

Widget* sub_0000000140C71E40();   // 0x0000000140C71E40
// iblis: differs this caller reads fields of the returned widget, so it takes the result as the object passed on to sub_1405FECC0
void sub_00000001405FECC0(Widget* pObject);   // 0x00000001405FECC0
void sub_00000001406420D0(void* pOwner, int nIndex, void* pArg1, int nMode);   // 0x00000001406420D0
// iblis: differs this caller passes the small constant 2 in the fourth slot, so it is an integer here

// 0x0000000140C720D0
void sub_0000000140C720D0()
{
    Widget* pObject = sub_0000000140C71E40();
    if (!pObject)
        return;
    sub_00000001405FECC0(pObject);
    Owner_140C720D0* pOwner = pObject->pOwner;
    if (!pOwner)
        return;
    Target_140C720D0* pTarget = pOwner->nMode == 0 ? pOwner->pFirst : pOwner->pSecond;
    if (!pTarget)
        return;
    sub_00000001406420D0(pOwner, 0, 0, 2);
    Sink_140C720D0* pSink = pTarget->pSink;
    if (!pSink)
        return;
    pSink->Notify(((SinkData_140C720D0*)pSink)->nValue);
}
