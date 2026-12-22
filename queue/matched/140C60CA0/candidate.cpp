struct D2Object140C60CA0Strc
{
    char pad0x00[0x30];
    void* p30;                          // 0x30
};

extern D2Object140C60CA0Strc* ChannelInvitation_default_instance_;   // 0x0000000141E0F9A8

// Returns the object's own value, or the default object's when it has none.
// 0x0000000140C60CA0
void* sub_0000000140C60CA0(D2Object140C60CA0Strc* pObject)
{
    void* p = pObject->p30;
    if (!p)
    {
        p = ChannelInvitation_default_instance_->p30;
    }
    return p;
}
