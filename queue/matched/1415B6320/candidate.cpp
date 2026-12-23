struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140651A90
{
    char aData[0x98];
};

struct Array_1415B6320
{
    Element_140651A90* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_0000000140651A90(Element_140651A90* pFirst, Element_140651A90* pLast);   // 0x0000000140651A90
extern Array_1415B6320 g_0000000141A86620;   // 0x0000000141A86620

// At-exit destructor of a global array.
// 0x00000001415B6320
void sub_00000001415B6320()
{
    sub_0000000140651A90(g_0000000141A86620.pData, g_0000000141A86620.pData + g_0000000141A86620.nCount);
    if (!(g_0000000141A86620.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141A86620.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141A86620.pData = nullptr;
    }
}
