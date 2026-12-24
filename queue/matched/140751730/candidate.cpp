struct sub_140751730_Object
{
    virtual ~sub_140751730_Object();
};

struct sub_140751730_Source
{
    virtual void Unk0();
    virtual void Unk8();
    virtual sub_140751730_Object* Get();
};

struct sub_140751730_Owner
{
    void* pUnk0;
    sub_140751730_Source* pSource;
};

// 0x0000000140751730
void sub_0000000140751730(sub_140751730_Owner* pOwner)
{
    if (pOwner->pSource)
    {
        delete pOwner->pSource->Get();
    }
}
