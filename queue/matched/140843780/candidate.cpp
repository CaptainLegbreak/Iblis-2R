// The holder of a small callback object: destroys the one it has and puts a new one in place.
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
extern const char g_000000014166C880[];   // 0x000000014166C880
struct IObject_140843780 { virtual void* Destroy(unsigned int nFlags); };
struct Target_140843780 { void* pTarget; };
// volatile is non-original: it only keeps the store of the target ahead of the vtable load, as in the image.
struct Object_140843780 { const void* volatile pVtbl; Target_140843780 tTarget; __forceinline Object_140843780(Target_140843780&& p) : tTarget(static_cast<Target_140843780&&>(p)) { pVtbl = g_000000014166C880; } };
struct Holder_140843780 { char aStorage[16]; bool bHeld; 
  __forceinline void Reset() { if (bHeld) ((IObject_140843780*)aStorage)->Destroy(0); }
};
// 0x0000000140843780
Holder_140843780* sub_0000000140843780(Holder_140843780* pHolder, Target_140843780 tTarget)
{
    pHolder->Reset();
    new (pHolder->aStorage) Object_140843780(static_cast<Target_140843780&&>(tTarget));
    pHolder->bHeld = true;
    return pHolder;
}
