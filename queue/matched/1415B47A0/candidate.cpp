// The compiler's atexit destructor of a global buffer: frees the owned memory unless its capacity is marked not owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141A44F60;   // 0x0000000141A44F60
struct String_140035890;
extern String_140035890 g_0000000141A44F50;   // 0x0000000141A44F50
// iblis: differs used here through its own type; the other unit only handles the pointer

// 0x00000001415B47A0
void sub_00000001415B47A0()
{
    struct Guard
    {
        ~Guard()
        {
            if (!(g_0000000141A44F60 & 0x8000000000000000ull))
            {
                void* pData = (*(void**)&g_0000000141A44F50);
                sub_0000000140BB4BD0()->Free(pData);
            }
        }
    } tGuard;
}
