struct sub_0000000141386200Strc
{
    char pad0[0x28];
    void* p28;
    char pad30[0x38];
    void* p68;
    char pad70[0x10];
    bool b80;
};

// 0x0000000141386200
bool sub_0000000141386200(sub_0000000141386200Strc* p)
{
    return p->p68 && p->p28 && p->b80;
}
