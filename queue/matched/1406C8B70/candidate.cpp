struct AllocatorVtbl_1406C8B70 { void* pSlot0; void* (*Alloc)(void* pSelf, unsigned long long nSize, unsigned long long nAlign); };
struct Allocator_1406C8B70 { AllocatorVtbl_1406C8B70* pVtbl; };
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141746C28;   // 0x0000000141746C28
struct Object_140666EE0;
Object_140666EE0* sub_0000000140666EE0(Object_140666EE0* pThis, const char* szName, void* pOwner);   // 0x0000000140666EE0
struct Object_1406C8B70 { void* pVtbl; unsigned char aBase[0x80]; void* p88; void* p90; void* p98; void* pA0; };

// Allocates a 0xA8-byte object from the global allocator, runs the base constructor,
// installs the derived vtable and clears the four trailing pointers.
// 0x00000001406C8B70
Object_1406C8B70* sub_00000001406C8B70(void* pUnused, void* pArg1, void* pArg2)
{
    Object_1406C8B70* pObj = (Object_1406C8B70*)((Allocator_1406C8B70*)((char*)&g_0000000141A87F18))->pVtbl->Alloc((char*)&g_0000000141A87F18, 0xA8, 4);
    if (pObj) {
        ((void*)sub_0000000140666EE0((Object_140666EE0*)pObj, (const char*)pArg1, pArg2));
        pObj->pVtbl = &g_0000000141746C28;
        pObj->p88 = 0;
        pObj->p90 = 0;
        pObj->p98 = 0;
        pObj->pA0 = 0;
        return pObj;
    }
    return 0;
}
