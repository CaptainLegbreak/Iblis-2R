struct AllocatorVtbl_140659210 { void* pSlot0; void* (*Alloc)(void* pSelf, unsigned long long nSize, unsigned long long nAlign); };
struct Allocator_140659210 { AllocatorVtbl_140659210* pVtbl; };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_000000014165A058;   // 0x000000014165A058
struct Object_1405F75A0;
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner);   // 0x00000001405F75A0
struct Object_140659210 { void* pVtbl; unsigned char aBase[0x80]; void* p88; void* p90; void* p98; void* pA0; };

// Allocates a 0xA8-byte object from the global allocator, runs the base constructor,
// installs the derived vtable and clears the four trailing pointers.
// 0x0000000140659210
Object_140659210* sub_0000000140659210(void* pUnused, void* pArg1, void* pArg2)
{
    Object_140659210* pObj = (Object_140659210*)((Allocator_140659210*)((char*)&g_0000000141998D18))->pVtbl->Alloc((char*)&g_0000000141998D18, 0xA8, 4);
    if (pObj) {
        ((void*)sub_00000001405F75A0((Object_1405F75A0*)pObj, (const char*)pArg1, pArg2));
        pObj->pVtbl = &g_000000014165A058;
        pObj->p88 = 0;
        pObj->p90 = 0;
        pObj->p98 = 0;
        pObj->pA0 = 0;
        return pObj;
    }
    return 0;
}
