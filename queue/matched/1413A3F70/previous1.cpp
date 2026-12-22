void sub_000000014131F280(void* p);   // 0x000000014131F280

struct sub_00000001413A3F70Owner
{
    char pad0[0x148];
    char* p148;
};

struct sub_00000001413A3F70Strc
{
    void* p0;
    sub_00000001413A3F70Owner* pOwner;
};

// 0x00000001413A3F70
void sub_00000001413A3F70(sub_00000001413A3F70Strc* p)
{
    char* pObj = p->pOwner->p148;
    if (pObj)
        sub_000000014131F280(pObj + 0xA0);
}
