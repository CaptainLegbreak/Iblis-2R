typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Owner_1408C14A0;
void sub_00000001408C14A0(Owner_1408C14A0* pOwner);   // 0x00000001408C14A0
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pMember);   // 0x0000000140778900
struct Owner_1408D2730;
void sub_00000001408D2730(Owner_1408D2730* pFirst, int nValue, unsigned int nCount);   // 0x00000001408D2730

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Member_1408C0ED0
{
    void* p00;

    __forceinline ~Member_1408C0ED0() { sub_0000000140778900(reinterpret_cast<RefArray_140778900*>(this)); }
};

struct Buffer_1408C0ED0
{
    void* pData;                            // 0x00

    __forceinline ~Buffer_1408C0ED0()
    {
        if (pData)
        {
            FreeMemory(pData);
            pData = nullptr;
        }
    }
};

struct Array_1408C0ED0
{
    Owner_1408D2730* pData;                 // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ~Array_1408C0ED0()
    {
        if (pData)
        {
            sub_00000001408D2730(pData, 0, nCount);
            if (pData)
            {
                FreeMemory(pData);
                pData = nullptr;
            }
        }
    }
};

struct Table_1408C0ED0
{
    char aUnk00[0x88];
    Buffer_1408C0ED0 tBuffer;               // 0x88
    char aUnk90[0x90];
    Member_1408C0ED0 tMember;               // 0x120

    __forceinline ~Table_1408C0ED0() { sub_00000001408C14A0(reinterpret_cast<Owner_1408C14A0*>(this)); }
};

struct Object_1408C0ED0
{
    Array_1408C0ED0 tArray;                 // 0x00
    char aUnk10[0x30];
    Table_1408C0ED0 tTable;                 // 0x40

    ~Object_1408C0ED0();
};

// Empties the table, then destroys its members and the array.
// 0x00000001408C0ED0
Object_1408C0ED0::~Object_1408C0ED0()
{
}


