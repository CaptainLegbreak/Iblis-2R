struct List_140B19870;
struct Link_140B19870;
void sub_0000000140B19870(List_140B19870* pList, Link_140B19870* pLink, void* pContext);   // 0x0000000140B19870
typedef void (*FreeFunc)(void* p);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Registry_140B15020 { void* p0; void* pFirst; char pad10[8]; unsigned long long nCount; };
struct Obj_140B15020 { char pad[0x10]; Registry_140B15020 tRegistry; };

inline void Clear_140B15020(Registry_140B15020* pRegistry)
{
    if (pRegistry)
    {
        while (pRegistry->nCount > 0)
            sub_0000000140B19870((List_140B19870*)pRegistry, (Link_140B19870*)pRegistry->pFirst, 0);
    }
}

// 0x0000000140B15020
void sub_0000000140B15020(Obj_140B15020* pObj)
{
    if (!pObj)
        return;
    Clear_140B15020(&pObj->tRegistry);
    gpfn_00000001418A86E8(pObj);
}
