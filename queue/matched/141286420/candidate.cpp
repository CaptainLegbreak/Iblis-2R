// 0x0000000141286420  forwards to virtual slot 5 with two fields of a context record

struct sub_0000000141286420_Result
{
    void* p0;
    void* p1;
    void* p2;
};

struct sub_0000000141286420_Context
{
    char pad00[0x30];
    void* pArg3;    // 0x30
    void* pArg4;    // 0x38
};

struct sub_0000000141286420_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual sub_0000000141286420_Result Slot5(void* pArg1, void* pArg2, void* pArg3, void* pArg4);

    sub_0000000141286420_Result Forward(void* pArg1, void* pArg2, const sub_0000000141286420_Context* pContext);
};

// 0x0000000141286420
sub_0000000141286420_Result sub_0000000141286420_Object::Forward(void* pArg1, void* pArg2, const sub_0000000141286420_Context* pContext)
{
    return Slot5(pArg1, pArg2, pContext->pArg3, pContext->pArg4);
}
