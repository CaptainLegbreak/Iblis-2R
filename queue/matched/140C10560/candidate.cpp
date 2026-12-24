struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C15F00
{
    void sub_0000000140C15F00();   // 0x0000000140C15F00
    unsigned char aUnknown00[0xA0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Slot_14049C970;
struct Owner_14049C970;
Slot_14049C970* sub_000000014049C970(Owner_14049C970* self);   // 0x000000014049C970
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

// 0x0000000140C10560
void sub_0000000140C10560(Ring_140C15F00* pEntry)
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)(((void*)sub_000000014049C970((Owner_14049C970*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C15F00();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
