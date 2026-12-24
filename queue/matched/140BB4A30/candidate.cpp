extern "C" long _InterlockedExchange(long volatile* p, long v);
extern "C" long long _InterlockedExchange64(long long volatile* p, long long v);
#pragma intrinsic(_InterlockedExchange, _InterlockedExchange64)
struct Ctx { char pad[0x148]; void* p148; };
struct Device
{
    char pad[0xB8];
    Ctx* pCtx;
    char pad2[0x508188 - 0xC0];
    volatile long nSlot;
    int pad3;
    volatile long long nHandle;
    volatile long nPending;
};
struct Obj { int nState; bool bActive; char pad[0x13]; Device* pDevice; };
void sub_00000001410AD3D0(void* p);   // 0x00000001410AD3D0

// 0x0000000140BB4A30
void sub_0000000140BB4A30(Obj* o)
{
    Device* d = o->pDevice;
    if (d)
    {
        _InterlockedExchange(&d->nPending, 0);
        _InterlockedExchange(&d->nSlot, -1);
        _InterlockedExchange64(&d->nHandle, 0);
        sub_00000001410AD3D0(d->pCtx->p148);
        if ((unsigned)(o->nState - 6) <= 1)
            o->nState = 0;
        o->bActive = false;
    }
}
