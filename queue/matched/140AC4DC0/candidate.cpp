class Obj {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06();
    virtual bool Query(int* p);
    char pad[0x13C - 8];
    int nBusy;
};

// 0x0000000140AC4DC0
bool sub_0000000140AC4DC0(Obj* o)
{
    if (o->nBusy > 0)
        return false;
    int n = 0;
    return o->Query(&n);
}
