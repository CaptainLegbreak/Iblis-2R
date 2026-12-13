extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct sub_00000001415B5A10_Service
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

// 0x0000000140BB4BD0
sub_00000001415B5A10_Service* sub_0000000140BB4BD0();

// 0x0000000141E27058
extern long* g_0000000141E27058;

// 0x00000001415B5A10
void sub_00000001415B5A10()
{
    long* pShared = g_0000000141E27058;
    if (_InterlockedDecrement(pShared) <= 0)
    {
        sub_0000000140BB4BD0()->Free(pShared);
    }
}
