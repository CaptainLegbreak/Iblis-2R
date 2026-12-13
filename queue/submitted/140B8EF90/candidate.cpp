void sub_0000000140B937E0(void* pRegistry, void* pHandle, int nFlags);   // 0x0000000140B937E0
typedef void (*FreeFunc)(void* p);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Registry_140B8EF90 { void* p0; void* pFirst; char pad10[8]; unsigned long long nCount; };
struct Obj_140B8EF90 { char pad[0x10]; Registry_140B8EF90 tRegistry; };

inline void Clear_140B8EF90(Registry_140B8EF90* pRegistry)
{
    if (pRegistry)
    {
        while (pRegistry->nCount > 0)
            sub_0000000140B937E0(pRegistry, pRegistry->pFirst, 0);
    }
}

// 0x0000000140B8EF90
void sub_0000000140B8EF90(Obj_140B8EF90* pObj)
{
    if (!pObj)
        return;
    Clear_140B8EF90(&pObj->tRegistry);
    gpfn_0000000141997548(pObj);
}
