// (standard)
// Constructs a renderer pass over its base: makes three handles through the render interface and binds each one to
// the matching shared resource from the render settings (one-element list).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_140280AE0;
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Result_14095E860
{
    void* p;
    Result_14095E860(const Result_14095E860&);
};
struct Interface_141C1C470
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfA0(); virtual void vfA8(); virtual void vfB0(); virtual void vfB8();
    virtual void vfC0(); virtual void vfC8(); virtual void vfD0(); virtual void vfD8();
    virtual void vfE0();
    virtual Result_14095E860 CreateHandle(void* pContext, Entry_140280AE0** ppHandle);   // 0xE8
    virtual void vfF0();
    virtual void Bind(Entry_140280AE0* pHandle, void* p2, void* p3, int nCount, void* const* ppResources);   // 0xF8
};
extern Interface_141C1C470* g_0000000141C1C470;   // 0x0000000141C1C470

extern void* g_00000001418BE870;   // 0x00000001418BE870
extern const char g_00000001416748C0[];   // 0x00000001416748C0

struct Resource_14095C7A0
{
    char pad00[0x38];
    void* pHandle;                          // 0x38
};

// A list with room for four pointers of its own; the capacity's top bit marks that storage.
struct SmallVec4_14095C7A0
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x20];                     // 0x18

    SmallVec4_14095C7A0()
    {
        pData = (void**)aInline;
        nSize = 0;
        nCapacity = 0x8000000000000004ull;
    }
    explicit SmallVec4_14095C7A0(void* p)
    {
        pData = (void**)aInline;
        nSize = 0;
        nCapacity = 0x8000000000000004ull;
        PushInline(p);
    }
    operator void**() const { return pData; }
    void PushInline(void* p)
    {
        pData[nSize] = p;
        ++nSize;
    }
    void** With(void* p)
    {
        PushInline(p);
        return pData;
    }
    ~SmallVec4_14095C7A0()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = (void*)pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Base_1409574F0
{
    Base_1409574F0();   // 0x00000001409574F0
    char padBase[0x1C0];
};

struct Pass_14095C7A0 : Base_1409574F0
{
    Entry_140280AE0* aHandles[3];           // 0x1C0

    Pass_14095C7A0();

    void InitHandle(int nIndex)
    {
        void* pContext = reinterpret_cast<char*>(sub_00000001407EA880()) + 0x1E0;
        g_0000000141C1C470->CreateHandle(pContext, &aHandles[nIndex]);
    }
};

// 0x000000014095C7A0
Pass_14095C7A0::Pass_14095C7A0()
{
    *(const void**)this = g_00000001416748C0;
    for (unsigned int i = 0; i < 3; ++i)
    {
        InitHandle(i);
        SmallVec4_14095C7A0 tList;
        g_0000000141C1C470->Bind(aHandles[i], nullptr, nullptr, 1, tList.With(((Resource_14095C7A0**)((char*)g_00000001418BE870 + 0x70))[i]->pHandle));
    }
}
