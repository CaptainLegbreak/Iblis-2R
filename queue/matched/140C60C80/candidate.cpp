struct D2Object140C60C80Strc
{
    char pad0x00[0x18];
    void* p18;                          // 0x18
};

extern D2Object140C60C80Strc* ChannelDescription_default_instance_;   // 0x0000000141E0F9C0

// Returns the object's own value, or the default object's when it has none.
// 0x0000000140C60C80
void* sub_0000000140C60C80(D2Object140C60C80Strc* pObject)
{
    void* p = pObject->p18;
    if (!p)
    {
        p = ChannelDescription_default_instance_->p18;
    }
    return p;
}
