void sub_00000001409A4740(char* pIndex, void* pKey);   // 0x00000001409A4740
// iblis: differs the callee reads only rcx and rdx; the 4-arg form comes from a forwarding thunk and two verified units call it with 2 args

struct sub_00000001409B7610_Item
{
    char aUnk00[0x18];
    void* pFirstKey;                        // 0x18
    char aUnk20[8];
    void* pSecondKey;                       // 0x28
};

class sub_00000001409B7610_Sink
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Release(sub_00000001409B7610_Item* pItem);   // +0x20
};

struct sub_00000001409B7610_Context
{
    char aUnk00[0x10];
    sub_00000001409B7610_Sink* pSink;       // 0x10
};

// 0x00000001409B7610
void sub_00000001409B7610(sub_00000001409B7610_Context* pThis, sub_00000001409B7610_Item* pItem)
{
    if (!pItem)
        return;
    sub_00000001409A4740(reinterpret_cast<char*>(pThis) + 0x8D8, pItem->pFirstKey);
    sub_00000001409A4740(reinterpret_cast<char*>(pThis) + 0x9D8, pItem->pSecondKey);
    pThis->pSink->Release(pItem);
}
