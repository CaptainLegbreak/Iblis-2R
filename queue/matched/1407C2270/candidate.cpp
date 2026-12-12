struct sub_1407C2270_Object
{
    virtual ~sub_1407C2270_Object();
};

struct sub_1407C2270_Source
{
    virtual void Unk0();
    virtual void Unk8();
    virtual sub_1407C2270_Object* Get();
};

struct sub_1407C2270_Owner
{
    void* pUnk0;
    sub_1407C2270_Source* pSource;
};

// 0x00000001407C2270
void sub_00000001407C2270(sub_1407C2270_Owner* pOwner)
{
    if (pOwner->pSource)
    {
        delete pOwner->pSource->Get();
    }
}
