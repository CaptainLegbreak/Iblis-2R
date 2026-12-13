void sub_0000000140A17350(char* pIndex, void* pKey);   // 0x0000000140A17350
// iblis: differs the callee reads only rcx and rdx; the 4-arg form comes from a forwarding thunk and two verified units call it with 2 args

struct sub_0000000140A2A220_Item
{
    char aUnk00[0x18];
    void* pFirstKey;                        // 0x18
    char aUnk20[8];
    void* pSecondKey;                       // 0x28
};

class sub_0000000140A2A220_Sink
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Release(sub_0000000140A2A220_Item* pItem);   // +0x20
};

struct sub_0000000140A2A220_Context
{
    char aUnk00[0x10];
    sub_0000000140A2A220_Sink* pSink;       // 0x10
};

// 0x0000000140A2A220
void sub_0000000140A2A220(sub_0000000140A2A220_Context* pThis, sub_0000000140A2A220_Item* pItem)
{
    if (!pItem)
        return;
    sub_0000000140A17350(reinterpret_cast<char*>(pThis) + 0x8D8, pItem->pFirstKey);
    sub_0000000140A17350(reinterpret_cast<char*>(pThis) + 0x9D8, pItem->pSecondKey);
    pThis->pSink->Release(pItem);
}
