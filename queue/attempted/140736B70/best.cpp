struct Isub_0000000140736790_Object
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_000000014174D7C8[];   // 0x000000014174D7C8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
void sub_0000000140724520(void* p0);   // 0x0000000140724520

struct Repeated_140736B70
{
    void* pData[3];         // 0x28
    ~Repeated_140736B70() { sub_0000000140724520(this); }
};

struct Base_140736B70
{
    const void* pVtbl;
    ~Base_140736B70() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_140736B70
{
    void* pData;            // 0x08
    ~Metadata_140736B70() { sub_0000000140A7CCF0(this); }
};

struct sub_0000000140736790_Object : Base_140736B70
{
    Metadata_140736B70 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    Isub_0000000140736790_Object* pFirst;        // 0x18
    Isub_0000000140736790_Object* pSecond;       // 0x20
    Repeated_140736B70 tRepeated;      // 0x28
    Isub_0000000140736790_Object* pThird;        // 0x40
    ~sub_0000000140736790_Object();
};

extern sub_0000000140736790_Object* const g_0000000141DDCDD8;   // 0x0000000141DDCDD8

// Message destructor: frees the three owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x0000000140736B70
void sub_0000000140736B70(sub_0000000140736790_Object* pMessage)
{
    pMessage->~sub_0000000140736790_Object();
}

inline sub_0000000140736790_Object::~sub_0000000140736790_Object()
{
    if (this == g_0000000141DDCDD8)
        pVtbl = g_000000014174D7C8;
    else
    {
        pVtbl = g_000000014174D7C8;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
        if (pThird)
            pThird->DeletingDestructor(1);
    }
}
