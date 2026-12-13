// Returns a function-local static of three pointer-sized fields, zeroed on first use and torn down at exit.
struct Holder_0000000140083570
{
    void* p00;
    void* p08;
    void* p10;

    Holder_0000000140083570() { p00 = nullptr; p08 = nullptr; p10 = nullptr; }
    ~Holder_0000000140083570();   // 0x000000014005E5C0
};

// 0x0000000140083570
Holder_0000000140083570* sub_0000000140083570()
{
    static Holder_0000000140083570 s_tHolder;
    return &s_tHolder;
}
