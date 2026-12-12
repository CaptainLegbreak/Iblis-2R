struct Obj_1409B56E0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual unsigned long long v6();
    char pad[0x30];
    unsigned long long q38;
};

// 0x00000001409B56E0
bool sub_00000001409B56E0(Obj_1409B56E0* p)
{
    return p->q38 >= p->v6();
}
