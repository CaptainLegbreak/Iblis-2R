struct D2Object140BE5870Strc
{
    char pad0x00[0x18];
    void* p18;                          // 0x18
};

extern D2Object140BE5870Strc* ChannelDescription_default_instance_;   // 0x0000000141D20800

// Returns the object's own value, or the default object's when it has none.
// 0x0000000140BE5870
void* sub_0000000140BE5870(D2Object140BE5870Strc* pObject)
{
    void* p = pObject->p18;
    if (!p)
    {
        p = ChannelDescription_default_instance_->p18;
    }
    return p;
}
