// A constructor: two null pointers, an invalid id (-1), a null pointer, a set flag, and an atomic counter stored as 0
// (a sequentially consistent store, hence the xchg).

extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

class sub_000000014078FBD0_Object
{
public:
    sub_000000014078FBD0_Object();

    void* m_pFirst;                 // +0x00
    void* m_pSecond;                // +0x08
    long long m_nId;                // +0x10
    void* m_pThird;                 // +0x18
    bool m_bEnabled;                // +0x20
    volatile long m_nCount;         // +0x24
};

// 0x000000014078FBD0
sub_000000014078FBD0_Object::sub_000000014078FBD0_Object()
    : m_pFirst(nullptr), m_pSecond(nullptr), m_nId(-1), m_pThird(nullptr), m_bEnabled(true)
{
    _InterlockedExchange(&m_nCount, 0);
}
