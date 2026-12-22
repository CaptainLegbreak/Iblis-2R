// The holder of a small callback object: destroys the one it has and puts a new one in place.
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
extern const char g_0000000141759930[];   // 0x0000000141759930
struct IObject_1408B4B40 { virtual void* Destroy(unsigned int nFlags); };
struct Target_1408B4B40 { void* pTarget; };
// volatile is non-original: it only keeps the store of the target ahead of the vtable load, as in the image.
struct Object_1408B4B40 { const void* volatile pVtbl; Target_1408B4B40 tTarget; __forceinline Object_1408B4B40(Target_1408B4B40&& p) : tTarget(static_cast<Target_1408B4B40&&>(p)) { pVtbl = g_0000000141759930; } };
struct Holder_1408B4B40 { char aStorage[16]; bool bHeld; 
  __forceinline void Reset() { if (bHeld) ((IObject_1408B4B40*)aStorage)->Destroy(0); }
};
// 0x00000001408B4B40
Holder_1408B4B40* sub_00000001408B4B40(Holder_1408B4B40* pHolder, Target_1408B4B40 tTarget)
{
    pHolder->Reset();
    new (pHolder->aStorage) Object_1408B4B40(static_cast<Target_1408B4B40&&>(tTarget));
    pHolder->bHeld = true;
    return pHolder;
}
