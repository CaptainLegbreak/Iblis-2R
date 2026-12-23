struct Handle_14131F280
{
    unsigned long long* Restart();   // 0x000000014131F280
};

struct sub_00000001413A3F90Owner
{
    char pad0[0x148];
    char* p148;
};

struct sub_00000001413A3F90Strc
{
    void* p0;
    sub_00000001413A3F90Owner* pOwner;
};

// 0x00000001413A3F90
void sub_00000001413A3F90(sub_00000001413A3F90Strc* p)
{
    char* pObj = p->pOwner->p148;
    if (pObj)
        ((Handle_14131F280*)(pObj + 0xB0))->Restart();
}
