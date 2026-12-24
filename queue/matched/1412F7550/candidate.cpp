struct sub_00000001412F7550Strc
{
    char pad0[0x28];
    void* p28;
    char pad30[0x38];
    void* p68;
    char pad70[0x10];
    bool b80;
};

// 0x00000001412F7550
bool sub_00000001412F7550(sub_00000001412F7550Strc* p)
{
    return p->p68 && p->p28 && p->b80;
}
