struct Link_14010D650;

#pragma pack(push, 1)
struct Unit_14010D650
{
    char pad00[0x34];
    Link_14010D650* pLink;   // 0x34
    int nState;              // 0x3C
    char pad40[0x12];
    int n52;                 // 0x52
};

struct Link_14010D650
{
    void* p00;                  // 0x00
    char pad08[0xC];
    Unit_14010D650* pUnit;      // 0x14
    char pad1C[0x34 - 0x1C];
};
#pragma pack(pop)

int sub_000000014064E080(Link_14010D650* pLink);   // 0x000000014064E080
void sub_000000014064C150(Link_14010D650* pLink);   // 0x000000014064C150

extern Link_14010D650* g_00000001419EBAE0;   // 0x00000001419EBAE0
// iblis: differs this is the data pointer of that array, typed with the 0x34-byte links this loop walks
extern unsigned long long g_00000001419EBAE8;   // 0x00000001419EBAE8
extern int g_0000000141EF6698;   // 0x0000000141EF6698

void sub_000000014064E370(void* pUnused);   // 0x000000014064E370

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001401701D0();   // 0x00000001401701D0
struct Object_1408241E0;
void sub_00000001408241E0(Object_1408241E0* pThis);   // 0x00000001408241E0

// Closes every link of the global table, as 0x14010D650 does for one unit: a live link records 0x14064E080's
// result on its unit and is closed, then the unit is set to state 2 and both pointers are cleared. Runs only
// in state 5, and applies the setting from 0x1401701D0 at the end.
// 0x00000001401AD190
void sub_00000001401AD190()
{
    if (g_0000000141EF6698 != 5)
        return;
    sub_000000014064E370(nullptr);
    for (unsigned long long i = 0; i < g_00000001419EBAE8; ++i)
    {
        Link_14010D650* pLink = &g_00000001419EBAE0[i];
        if (pLink->p00)
        {
            if (pLink->pUnit)
                pLink->pUnit->n52 = sub_000000014064E080(pLink);
            sub_000000014064C150(pLink);
        }
        if (pLink->pUnit)
        {
            pLink->pUnit->nState = 2;
            pLink->pUnit->pLink = 0;
            pLink->pUnit = 0;
        }
    }
    sub_00000001408241E0((Object_1408241E0*)sub_00000001401701D0());
}
