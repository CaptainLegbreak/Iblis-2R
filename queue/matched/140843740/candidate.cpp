// The holder of a small callback object: destroys the one it has and puts a new one in place.
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
extern const char g_000000014166C780[];   // 0x000000014166C780
struct IObject_140843740 { virtual void* Destroy(unsigned int nFlags); };
struct Target_140843740 { void* pTarget; };
// volatile is non-original: it only keeps the store of the target ahead of the vtable load, as in the image.
struct Object_140843740 { const void* volatile pVtbl; Target_140843740 tTarget; __forceinline Object_140843740(Target_140843740&& p) : tTarget(static_cast<Target_140843740&&>(p)) { pVtbl = g_000000014166C780; } };
struct Holder_140843740 { char aStorage[16]; bool bHeld; 
  __forceinline void Reset() { if (bHeld) ((IObject_140843740*)aStorage)->Destroy(0); }
};
// 0x0000000140843740
Holder_140843740* sub_0000000140843740(Holder_140843740* pHolder, Target_140843740 tTarget)
{
    pHolder->Reset();
    new (pHolder->aStorage) Object_140843740(static_cast<Target_140843740&&>(tTarget));
    pHolder->bHeld = true;
    return pHolder;
}
