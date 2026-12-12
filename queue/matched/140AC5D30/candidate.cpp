class C {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void f(void* out, void* z, void* a);
};

// 0x0000000140AC5D30
void* sub_0000000140AC5D30(C* c, void* out, void* a)
{
    c->f(out, 0, a);
    return out;
}
