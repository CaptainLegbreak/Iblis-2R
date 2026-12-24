struct D2Object140BE58B0Strc
{
    char pad0x00[0x18];
    void* p18;                          // 0x18
};

extern D2Object140BE58B0Strc* SubscribeResponse_default_instance_;   // 0x0000000141D20BA8

// Returns the object's own value, or the default object's when it has none.
// 0x0000000140BE58B0
void* sub_0000000140BE58B0(D2Object140BE58B0Strc* pObject)
{
    void* p = pObject->p18;
    if (!p)
    {
        p = SubscribeResponse_default_instance_->p18;
    }
    return p;
}
