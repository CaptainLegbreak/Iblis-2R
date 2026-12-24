struct _RTL_SRWLOCK{void* value;};
extern "C" __declspec(dllimport) unsigned char TryAcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
extern _RTL_SRWLOCK g_0000000141D60520; // 0x0000000141D60520
void sub_0000000140D86C40(void*); // 0x0000000140D86C40
void sub_00000001408DDF30(void*); // 0x00000001408DDF30
// iblis: differs actual observed RCX allocation argument, legacy empty prototype.
struct Owner{void* first;void* second;char gap[0x38];void* buffer;};
inline void Release(void*& value){if(value){if(TryAcquireSRWLockExclusive(&g_0000000141D60520)!=1)AcquireSRWLockExclusive(&g_0000000141D60520);sub_0000000140D86C40(value);ReleaseSRWLockExclusive(&g_0000000141D60520);value=nullptr;}}
// Inferred first-party owner cleanup; external middleware frees remain opaque calls.
// 0x00000001408878A0
void sub_00000001408878A0(Owner* self){Release(self->first);Release(self->second);if(self->buffer)sub_00000001408DDF30(self->buffer);self->buffer=nullptr;}

