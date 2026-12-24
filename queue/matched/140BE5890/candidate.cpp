struct D2Object140BE5890Strc
{
    char pad0x00[0x30];
    void* p30;                          // 0x30
};

extern D2Object140BE5890Strc* ChannelInvitation_default_instance_;   // 0x0000000141D207E8

// Returns the object's own value, or the default object's when it has none.
// 0x0000000140BE5890
void* sub_0000000140BE5890(D2Object140BE5890Strc* pObject)
{
    void* p = pObject->p30;
    if (!p)
    {
        p = ChannelInvitation_default_instance_->p30;
    }
    return p;
}
