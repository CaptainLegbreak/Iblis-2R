// A global's atexit destructor, written as a plain function: deletes the lock at 0x142A34698 (inside the object),
// then destroys the object at 0x142A34600 through 0x14122FAA0.

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122FAA0(void* pObject);   // 0x000000014122FAA0
extern D2LogLockStrc g_0000000142A34698;   // 0x0000000142A34698
extern char g_0000000142A34600;   // 0x0000000142A34600

// 0x0000000141C7D160
void sub_0000000141C7D160()
{
    sub_0000000140078D20_DeleteLock(&g_0000000142A34698);
    sub_000000014122FAA0(&g_0000000142A34600);
}
