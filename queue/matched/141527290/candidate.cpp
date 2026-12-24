extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct sub_0000000141527290_Service
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

// 0x0000000140B3AC60
sub_0000000141527290_Service* sub_0000000140B3AC60();

// 0x0000000141D37DD8
extern long* g_0000000141D37DD8;

// 0x0000000141527290
void sub_0000000141527290()
{
    long* pShared = g_0000000141D37DD8;
    if (_InterlockedDecrement(pShared) <= 0)
    {
        sub_0000000140B3AC60()->Free(pShared);
    }
}
