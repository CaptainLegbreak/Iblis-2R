// 0x00000001413C13A0  (D2R-only)
// Under the object's lock, counts one more user and starts the member at +0x10 (0x1412347B0) for the first.
// Written from the disassembly.

struct D2PoolLock;

struct Counted1413C13A0
{
    char tLock[8];                                     // +0x00
    unsigned long long nUsers;                         // +0x08
    char tMember[8];                                   // +0x10

    void sub_00000001413C13A0();
};

void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90
void sub_00000001412347B0(void* pMember);   // 0x00000001412347B0

// 0x00000001413C13A0
void Counted1413C13A0::sub_00000001413C13A0()
{
    sub_000000014122AD60(reinterpret_cast<D2PoolLock*>(this));
    if (++nUsers == 1)
        sub_00000001412347B0(tMember);

    sub_000000014122AD90(reinterpret_cast<D2PoolLock*>(this));
}
