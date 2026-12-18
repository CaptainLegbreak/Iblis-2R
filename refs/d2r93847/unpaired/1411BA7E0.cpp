// D2R-only: a constructor: runs the base's, sets this class's vtable, then initialises the lock at +0x50.
// Written from the disassembly (the destructor is 0x1411BA810).

struct D2LogLockStrc;

struct Unk_1411BA7E0
{
    const void* pVtable;   // +0x00
};

extern const void* const g_0000000141E8BD80;   // 0x0000000141E8BD80

void sub_00000001411C53F0(void* pThis);   // 0x00000001411C53F0
bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70

// 0x00000001411BA7E0
Unk_1411BA7E0* sub_00000001411BA7E0(Unk_1411BA7E0* pThis)
{
    sub_00000001411C53F0(pThis);
    pThis->pVtable = &g_0000000141E8BD80;
    sub_000000014122AD70_InitLock(reinterpret_cast<D2LogLockStrc*>(reinterpret_cast<char*>(pThis) + 0x50));
    return pThis;
}
