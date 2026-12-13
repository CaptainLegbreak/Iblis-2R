typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called like the free hook, with the object and a zero flag

struct sub_00000001407EBCF0_Obj
{
    virtual void Destroy(int nFlags);
};

extern bool g_0000000141EF9E2D;   // 0x0000000141EF9E2D
extern sub_00000001407EBCF0_Obj* g_0000000141DEA0B8;   // 0x0000000141DEA0B8

// Destroys and frees the global object if it was created, then clears it.
// 0x00000001407EBCF0
void sub_00000001407EBCF0()
{
    if (g_0000000141EF9E2D)
    {
        sub_00000001407EBCF0_Obj* pObj = g_0000000141DEA0B8;
        if (pObj)
        {
            pObj->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pObj, 0);
            else
                sub_00000001407E3030(pObj, 0);
        }
        g_0000000141EF9E2D = false;
    }
    g_0000000141DEA0B8 = 0;
}
