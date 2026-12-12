class C {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void on(); virtual void off();
    char pad[0x49];
    bool flag;
    void set(bool v);
};

// 0x000000014066E500
void C::set(bool v)
{
    bool old = flag;
    flag = v;
    if (old != v) {
        if (v)
            on();
        else
            off();
    }
}
