// The holder of a small callback object: destroys the one it has and puts a new one in place.
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
extern const char g_0000000141759A08[];   // 0x0000000141759A08
struct IObject_1408B4B80 { virtual void* Destroy(unsigned int nFlags); };
struct Target_1408B4B80 { void* pTarget; };
// volatile is non-original: it only keeps the store of the target ahead of the vtable load, as in the image.
struct Object_1408B4B80 { const void* volatile pVtbl; Target_1408B4B80 tTarget; __forceinline Object_1408B4B80(Target_1408B4B80&& p) : tTarget(static_cast<Target_1408B4B80&&>(p)) { pVtbl = g_0000000141759A08; } };
struct Holder_1408B4B80 { char aStorage[16]; bool bHeld; 
  __forceinline void Reset() { if (bHeld) ((IObject_1408B4B80*)aStorage)->Destroy(0); }
};
// 0x00000001408B4B80
Holder_1408B4B80* sub_00000001408B4B80(Holder_1408B4B80* pHolder, Target_1408B4B80 tTarget)
{
    pHolder->Reset();
    new (pHolder->aStorage) Object_1408B4B80(static_cast<Target_1408B4B80&&>(tTarget));
    pHolder->bHeld = true;
    return pHolder;
}
