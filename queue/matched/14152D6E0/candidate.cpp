extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct sub_000000014152D6E0_Service
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

// 0x0000000140B3AC60
sub_000000014152D6E0_Service* sub_0000000140B3AC60();

// 0x0000000141D5FBB8
extern long* g_0000000141D5FBB8;

// 0x000000014152D6E0
void sub_000000014152D6E0()
{
    long* pShared = g_0000000141D5FBB8;
    if (_InterlockedDecrement(pShared) <= 0)
    {
        sub_0000000140B3AC60()->Free(pShared);
    }
}
