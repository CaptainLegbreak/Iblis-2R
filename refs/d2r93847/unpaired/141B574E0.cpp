// 0x0000000141B574E0  returns a copy of the 16-byte value at +0x08 taken under the object's lock
// (0x14122AD60 / 0x14122AD90)
// D2R-only.

struct sub_0000000141B574E0_Value
{
    unsigned long long a;
    unsigned long long b;
};

struct D2PoolLock;

struct sub_0000000141B574E0_Object
{
    void* pLock;                                       // +0x00 (the lock's state; the object is the lock)
    sub_0000000141B574E0_Value tValue;                 // +0x08

    sub_0000000141B574E0_Value sub_0000000141B574E0();
};

void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90

// 0x0000000141B574E0
sub_0000000141B574E0_Value sub_0000000141B574E0_Object::sub_0000000141B574E0()
{
    sub_000000014122AD60((D2PoolLock*)this);
    sub_0000000141B574E0_Value tValue = this->tValue;
    sub_000000014122AD90((D2PoolLock*)this);
    return tValue;
}
