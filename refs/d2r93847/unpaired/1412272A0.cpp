// Destructor: runs 0x14122AD60 and 0x14122AD90 on the object, destroys the members at +0x10 and +0x08
// (0x140F855D0), then deletes the lock (0x140078D20). Written from the disassembly.

struct D2PoolLock;
struct D2LogLockStrc;

void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90
void sub_0000000140F855D0(void* pMember);   // 0x0000000140F855D0
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

struct sub_00000001412272A0_Object
{
    void* p00;                                       // +0x00
    void* p08;                                       // +0x08
    void* p10;                                       // +0x10
};

// 0x00000001412272A0
void sub_00000001412272A0(sub_00000001412272A0_Object* pObject)
{
    sub_000000014122AD60(reinterpret_cast<D2PoolLock*>(pObject));
    sub_000000014122AD90(reinterpret_cast<D2PoolLock*>(pObject));
    sub_0000000140F855D0(&pObject->p10);
    sub_0000000140F855D0(&pObject->p08);
    sub_0000000140078D20_DeleteLock(reinterpret_cast<D2LogLockStrc*>(pObject));
}
