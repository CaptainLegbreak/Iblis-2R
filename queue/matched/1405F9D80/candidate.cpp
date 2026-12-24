// Scalar deleting destructor of a 0xEA8-byte panel: destroys its trailing widget, eight owned blocks, an optional
// buffer and four arrays of handles, runs the base destructor, then frees the object when asked.
class Heap_1405F9D80
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Obj;
void sub_000000014005FD80(Obj* pBlock);   // 0x000000014005FD80
struct sub_000000014005CC00_Handle;
void sub_000000014005CC00(sub_000000014005CC00_Handle* pHandle);   // 0x000000014005CC00
void sub_00000001401865C0(void* pObject);   // 0x00000001401865C0
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Panel_140603E40 { ~Panel_140603E40(); };   // 0x0000000140603E40

struct Block_1405F9D80
{
    char aData[0x20];

    ~Block_1405F9D80() { sub_000000014005FD80((Obj*)this); }
};

struct Handle_1405F9D80
{
    char aData[0x28];

    ~Handle_1405F9D80() { sub_000000014005CC00((sub_000000014005CC00_Handle*)this); }
};

struct Buffer_1405F9D80
{
    void* pData;                            // 0x00

    ~Buffer_1405F9D80()
    {
        if (pData)
            ((Heap_1405F9D80*)((char*)&g_0000000141998D18))->Free(pData);
    }
};

struct Trailer_1405F9D80
{
    char aData[0x250];

    ~Trailer_1405F9D80() { sub_00000001401865C0(this); }
};

struct Object_1405F9D80 : Panel_140603E40
{
    char unk0x000[0x560];
    Handle_1405F9D80 a560[4];               // 0x560
    char unk0x600[0x688 - 0x600];
    Handle_1405F9D80 a688[8];               // 0x688
    char unk0x7C8[0x898 - 0x7C8];
    Handle_1405F9D80 a898[8];               // 0x898
    Handle_1405F9D80 a9D8[8];               // 0x9D8
    char unk0xB18[0xB40 - 0xB18];
    Buffer_1405F9D80 tBuffer;               // 0xB40
    char unk0xB48[0xB50 - 0xB48];
    Block_1405F9D80 aBlocks[8];             // 0xB50
    char unk0xC50[0xC58 - 0xC50];
    Trailer_1405F9D80 tTrailer;             // 0xC58
};

// 0x00000001405F9D80
void* sub_00000001405F9D80(Object_1405F9D80* pObject, unsigned int nFlags)
{
    pObject->~Object_1405F9D80();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1405F9D80*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0xEA8);
    }
    return pObject;
}
