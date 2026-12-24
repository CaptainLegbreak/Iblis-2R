struct Obj_140942A90
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual unsigned long long v6();
    char pad[0x30];
    unsigned long long q38;
};

// 0x0000000140942A90
bool sub_0000000140942A90(Obj_140942A90* p)
{
    return p->q38 >= p->v6();
}
