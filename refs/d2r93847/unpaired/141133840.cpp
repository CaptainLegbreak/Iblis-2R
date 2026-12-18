// Releases the object at +0x180 (0x141A64A20) and clears it, the value at +0x188 and the count at +0x178. Written
// from the disassembly.

struct sub_0000000141133840_Object
{
    char _unk0x000[0x178];
    int n178;                                        // +0x178
    char _unk0x17C[0x4];
    void* p180;                                      // +0x180
    unsigned long long n188;                         // +0x188
};

void sub_0000000141A64A20(void* pObject);   // 0x0000000141A64A20

// 0x0000000141133840
void sub_0000000141133840(sub_0000000141133840_Object* pObject)
{
    if (pObject->p180)
    {
        sub_0000000141A64A20(pObject->p180);
    }
    pObject->p180 = nullptr;
    pObject->n188 = 0;
    pObject->n178 = 0;
}
