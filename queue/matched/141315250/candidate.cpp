struct Handle_141298CD0
{
    unsigned long long* Restart();   // 0x0000000141298CD0
};

struct sub_0000000141315250Owner
{
    char pad0[0x148];
    char* p148;
};

struct sub_0000000141315250Strc
{
    void* p0;
    sub_0000000141315250Owner* pOwner;
};

// 0x0000000141315250
void sub_0000000141315250(sub_0000000141315250Strc* p)
{
    char* pObj = p->pOwner->p148;
    if (pObj)
        ((Handle_141298CD0*)(pObj + 0xB0))->Restart();
}
