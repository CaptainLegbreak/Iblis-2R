typedef void (*Free_00000001407F08C0)(void* pMemory, int nFlags);
extern Free_00000001407F08C0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Owner_140932D10;
void sub_0000000140932D10(Owner_140932D10* pOwner);   // 0x0000000140932D10
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pMember);   // 0x00000001407E9A20
struct Owner_140944060;
void sub_0000000140944060(Owner_140944060* pFirst, int nValue, unsigned int nCount);   // 0x0000000140944060

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Member_140932740
{
    void* p00;

    __forceinline ~Member_140932740() { sub_00000001407E9A20(reinterpret_cast<RefArray_1407E9A20*>(this)); }
};

struct Buffer_140932740
{
    void* pData;                            // 0x00

    __forceinline ~Buffer_140932740()
    {
        if (pData)
        {
            FreeMemory(pData);
            pData = nullptr;
        }
    }
};

struct Array_140932740
{
    Owner_140944060* pData;                 // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ~Array_140932740()
    {
        if (pData)
        {
            sub_0000000140944060(pData, 0, nCount);
            if (pData)
            {
                FreeMemory(pData);
                pData = nullptr;
            }
        }
    }
};

struct Table_140932740
{
    char aUnk00[0x88];
    Buffer_140932740 tBuffer;               // 0x88
    char aUnk90[0x90];
    Member_140932740 tMember;               // 0x120

    __forceinline ~Table_140932740() { sub_0000000140932D10(reinterpret_cast<Owner_140932D10*>(this)); }
};

struct Object_140932740
{
    Array_140932740 tArray;                 // 0x00
    char aUnk10[0x30];
    Table_140932740 tTable;                 // 0x40

    ~Object_140932740();
};

// Empties the table, then destroys its members and the array.
// 0x0000000140932740
Object_140932740::~Object_140932740()
{
}


