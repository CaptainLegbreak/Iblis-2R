// Scalar deleting destructor of a 0xEA8-byte panel: destroys its trailing widget, eight owned blocks, an optional
// buffer and four arrays of handles, runs the base destructor, then frees the object when asked.
class Heap_1406696C0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Obj;
void sub_0000000140064C80(Obj* pBlock);   // 0x0000000140064C80
struct sub_000000014005CBF0_Handle;
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pHandle);   // 0x000000014005CBF0
void sub_00000001401C89E0(void* pObject);   // 0x00000001401C89E0
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Panel_1406736F0 { ~Panel_1406736F0(); };   // 0x00000001406736F0

struct Block_1406696C0
{
    char aData[0x20];

    ~Block_1406696C0() { sub_0000000140064C80((Obj*)this); }
};

struct Handle_1406696C0
{
    char aData[0x28];

    ~Handle_1406696C0() { sub_000000014005CBF0((sub_000000014005CBF0_Handle*)this); }
};

struct Buffer_1406696C0
{
    void* pData;                            // 0x00

    ~Buffer_1406696C0()
    {
        if (pData)
            ((Heap_1406696C0*)((char*)&g_0000000141A87F18))->Free(pData);
    }
};

struct Trailer_1406696C0
{
    char aData[0x250];

    ~Trailer_1406696C0() { sub_00000001401C89E0(this); }
};

struct Object_1406696C0 : Panel_1406736F0
{
    char unk0x000[0x560];
    Handle_1406696C0 a560[4];               // 0x560
    char unk0x600[0x688 - 0x600];
    Handle_1406696C0 a688[8];               // 0x688
    char unk0x7C8[0x898 - 0x7C8];
    Handle_1406696C0 a898[8];               // 0x898
    Handle_1406696C0 a9D8[8];               // 0x9D8
    char unk0xB18[0xB40 - 0xB18];
    Buffer_1406696C0 tBuffer;               // 0xB40
    char unk0xB48[0xB50 - 0xB48];
    Block_1406696C0 aBlocks[8];             // 0xB50
    char unk0xC50[0xC58 - 0xC50];
    Trailer_1406696C0 tTrailer;             // 0xC58
};

// 0x00000001406696C0
void* sub_00000001406696C0(Object_1406696C0* pObject, unsigned int nFlags)
{
    pObject->~Object_1406696C0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1406696C0*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0xEA8);
    }
    return pObject;
}
