extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Args { void* p; void** pp; };
struct VArgs { void* volatile p; void** volatile pp; };
void sub_00000001414E6D20(void* pObject, void* pValue, int nMode);   // 0x00000001414E6D20

// 0x00000001414E6C90
void sub_00000001414E6C90(void* pObject, void** ppValue)
{
    VArgs t = { pObject, ppValue }; _ReadWriteBarrier();
    sub_00000001414E6D20(pObject, *t.pp, 2); _ReadWriteBarrier();
}
