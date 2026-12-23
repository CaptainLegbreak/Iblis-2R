extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Args { void* p; void** pp; };
struct VArgs { void* volatile p; void** volatile pp; };
void sub_0000000141575360(void* pObject, void* pValue, int nMode);   // 0x0000000141575360

// 0x00000001415752D0
void sub_00000001415752D0(void* pObject, void** ppValue)
{
    VArgs t = { pObject, ppValue }; _ReadWriteBarrier();
    sub_0000000141575360(pObject, *t.pp, 2); _ReadWriteBarrier();
}
