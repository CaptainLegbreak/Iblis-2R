inline void* operator new(unsigned long long, void* pWhere) throw() { return pWhere; }

struct Base_140F62C30
{
    void* pVtable;
};
void sub_0000000140F62900(Base_140F62C30* pObject);   // 0x0000000140F62900
extern void* g_00000001417B0E30[];   // 0x00000001417B0E30

struct Object_140F62C30 : Base_140F62C30
{
    int n08;
    int n0C;
    int n10;
    short n14;
    int n18;
    unsigned char aUnknown1C[0x1C];
    void* p38;
    void* p40;
    void* p48;

    Object_140F62C30()
    {
        sub_0000000140F62900(this);
        n08 = 0;
        n0C = 0;
        n18 = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        n10 = 0;
        n14 = 0;
        pVtable = g_00000001417B0E30;
    }
};

// 0x0000000140F62C30
Object_140F62C30* sub_0000000140F62C30(void* pMemory)
{
    return new (pMemory) Object_140F62C30();
}
