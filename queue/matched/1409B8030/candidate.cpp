namespace dbg_14101D930 {
struct sub_000000014101D930_Flags
{
    bool bFirst;
    bool bSecond;
};

static __forceinline sub_000000014101D930_Flags* sub_000000014101D930(sub_000000014101D930_Flags* pFlags)
{
    pFlags->bFirst = false;
    pFlags->bSecond = false;
    return pFlags;
}

}
namespace dbg_1432B4500 {
struct Object_1432B4500;
struct Object_1432B4500
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
};

namespace pmPackedTextureDesc { int Type(Object_1432B4500* pArg1); }

static __forceinline int pmPackedTextureDesc::Type(Object_1432B4500* pArg1)
{
    return pArg1->n04 & 0xF;
}

}
namespace dbg_1432B3680 {
enum class Byte : unsigned char {};
struct Object_1432B4500;
struct Object_1432B4500
{
    char _unk0x00[0x4];
    unsigned int n04;                       // 0x04
};

namespace pmPackedTextureDesc {
static __forceinline int Type(Object_1432B4500* a0) { return dbg_1432B4500::pmPackedTextureDesc::Type((dbg_1432B4500::Object_1432B4500*)a0); }
}

namespace pmPackedTextureDesc { int ArrayLayers(Object_1432B4500* pArg1); }

static __forceinline int pmPackedTextureDesc::ArrayLayers(Object_1432B4500* pArg1)
{
    return Byte(pmPackedTextureDesc::Type(pArg1)) != Byte(8) ? (pArg1->n04 >> 12 & 0x7FF) + 1 : 1;
}

}
namespace dbg_1432B3A10 {
struct Object_1432B3A10;
struct Object_1432B3A10
{
    char _unk0x00[0x4];
    unsigned int n04;                       // 0x04
};

static __forceinline int sub_00000001432B3A10(Object_1432B3A10* pArg1)
{
    return pArg1->n04 >> 4 & 0xFF;
}

}
namespace dbg_1432B3BC0 {
struct Object_1432B3BC0;
struct Object_1432B3BC0
{
    char _unk0x00[0x4];
    unsigned int n04;                       // 0x04
};

namespace pmPackedTextureDesc { int MipLevels(Object_1432B3BC0* pArg1); }

static __forceinline int pmPackedTextureDesc::MipLevels(Object_1432B3BC0* pArg1)
{
    return (pArg1->n04 >> 23 & 0xF) + 1;
}

}
namespace dbg_1432E95B0 {
struct Object_1432E95B0;
struct Object_1432E95B0
{
    char _unk0x00[0x8];
    unsigned int n08;                       // 0x08
};

static __forceinline int sub_00000001432E95B0(Object_1432E95B0* pArg1)
{
    return pArg1->n08 >> 5 & 1;
}

}
namespace dbg_1432E95D0 {
enum class Byte : unsigned char {};
struct Object_1432B4500;
struct Object_1432B4500
{
    char _unk0x00[0x4];
    unsigned int n04;                       // 0x04
};

namespace pmPackedTextureDesc {
static __forceinline int Type(Object_1432B4500* a0) { return dbg_1432B4500::pmPackedTextureDesc::Type((dbg_1432B4500::Object_1432B4500*)a0); }
}

namespace pmPackedTextureDesc { int Depth(Object_1432B4500* pArg1); }

static __forceinline int pmPackedTextureDesc::Depth(Object_1432B4500* pArg1)
{
    return Byte(pmPackedTextureDesc::Type(pArg1)) == Byte(8) ? (pArg1->n04 >> 12 & 0x7FF) + 1 : 1;
}

}
namespace dbg_1432E9620 {
struct Object_1432E9620;
struct Object_1432E9620
{
    char _unk0x00[0x8];
    unsigned int n08;                       // 0x08
};

static __forceinline int sub_00000001432E9620(Object_1432E9620* pArg1)
{
    return pArg1->n08 >> 6 & 1;
}

}
namespace dbg_1432E9840 {
static __forceinline int sub_00000001432E9840(unsigned int* pArg1)
{
    return (*pArg1 >> 16 & 0xFFFF) + 1;
}

}
namespace dbg_1432E99D0 {
struct Object_1432E99D0;
struct Object_1432E99D0
{
    char _unk0x00[0x4];
    unsigned int n04;                       // 0x04
};

static __forceinline int sub_00000001432E99D0(Object_1432E99D0* pArg1)
{
    return pArg1->n04 >> 27 & 7;
}

}
namespace dbg_1432E9F40 {
struct Object_1432E9F40;
struct Object_1432E9F40
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
};

static __forceinline int sub_00000001432E9F40(Object_1432E9F40* pArg1)
{
    return pArg1->n08 & 0x1F;
}

}
namespace dbg_1432EA020 {
static __forceinline int sub_00000001432EA020(int* pArg1)
{
    return (*pArg1 & 0xFFFF) + 1;
}

}
struct Object_1432B3A10;
struct Object_1432B3BC0;
struct Object_1432B4500;
struct Object_1432E95B0;
struct Object_1432E9620;
struct Object_1432E99D0;
struct Object_1432E9D70;
struct Object_1432E9D70_1;
struct Object_1432E9D70_2;
struct Object_1432E9F40;
struct Object_1432E9D70_2
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
};
#pragma pack(push, 1)
struct Object_1432E9D70_1
{
    void* _unk0x00[1];
    char _unk0x08;
};
#pragma pack(pop)
struct Object_1432E9D70
{
    unsigned char type;                     // 0x00
    char _unk0x01[0x3];
    int usage;                              // 0x04
    unsigned char format;                   // 0x08
    Object_1432E9D70_1 layout;              // 0x09
    char _unk0x12[0x2];
    Object_1432E9D70_2 extent;              // 0x14
    int arrayLayers;                        // 0x20
    int mipLevels;                          // 0x24
    unsigned char sampleCount;              // 0x28
    char _unk0x29[0x13];
    unsigned char allowsFormatConversion;   // 0x3C
    unsigned char disableCompression;       // 0x3D
    unsigned char memoryless;               // 0x3E
};
struct Object_1432B4500
{
    char _unk0x00[0x8];
    unsigned int n08;                       // 0x08
};

static __forceinline void* Object_143363630_1(void* a0) { return (void*)dbg_14101D930::sub_000000014101D930((dbg_14101D930::sub_000000014101D930_Flags*)a0); }
namespace pmPackedTextureDesc {
static __forceinline int ArrayLayers(void* a0) { return dbg_1432B3680::pmPackedTextureDesc::ArrayLayers((dbg_1432B3680::Object_1432B4500*)a0); }
}
static __forceinline int sub_00000001432B3A10(Object_1432B3A10* a0) { return dbg_1432B3A10::sub_00000001432B3A10((dbg_1432B3A10::Object_1432B3A10*)a0); }
namespace pmPackedTextureDesc {
static __forceinline int MipLevels(Object_1432B3BC0* a0) { return dbg_1432B3BC0::pmPackedTextureDesc::MipLevels((dbg_1432B3BC0::Object_1432B3BC0*)a0); }
}
namespace pmPackedTextureDesc {
static __forceinline int Type(Object_1432B4500* a0) { return dbg_1432B4500::pmPackedTextureDesc::Type((dbg_1432B4500::Object_1432B4500*)a0); }
}
static __forceinline int sub_00000001432E95B0(Object_1432E95B0* a0) { return dbg_1432E95B0::sub_00000001432E95B0((dbg_1432E95B0::Object_1432E95B0*)a0); }
namespace pmPackedTextureDesc {
static __forceinline int Depth(void* a0) { return dbg_1432E95D0::pmPackedTextureDesc::Depth((dbg_1432E95D0::Object_1432B4500*)a0); }
}
static __forceinline int sub_00000001432E9620(Object_1432E9620* a0) { return dbg_1432E9620::sub_00000001432E9620((dbg_1432E9620::Object_1432E9620*)a0); }
static __forceinline int sub_00000001432E9840(unsigned int* a0) { return dbg_1432E9840::sub_00000001432E9840((unsigned int*)a0); }
static __forceinline int sub_00000001432E99D0(Object_1432E99D0* a0) { return dbg_1432E99D0::sub_00000001432E99D0((dbg_1432E99D0::Object_1432E99D0*)a0); }
static __forceinline int sub_00000001432E9F40(Object_1432E9F40* a0) { return dbg_1432E9F40::sub_00000001432E9F40((dbg_1432E9F40::Object_1432E9F40*)a0); }
static __forceinline int sub_00000001432EA020(int* a0) { return dbg_1432EA020::sub_00000001432EA020((int*)a0); }

// The body is written here because the caller keeps its own argument in a register that this function leaves alone,
// which the compiler can only know from the body. Its source is the one already matched.
namespace pmPackedTextureDesc {
// 0x00000001409ABD40
static __declspec(noinline) void Unpack(Object_1432B4500* pArg1, Object_1432E9D70* desc)
{
    desc->type = pmPackedTextureDesc::Type(pArg1);
    desc->format = sub_00000001432B3A10((Object_1432B3A10*)pArg1);
    Object_1432E9D70_1 tLocal1;
    Object_143363630_1(&tLocal1);
    desc->layout = tLocal1;
    Object_1432E9D70_2 tLocal2;
    tLocal2.n00 = sub_00000001432EA020((int*)pArg1);
    tLocal2.n04 = sub_00000001432E9840((unsigned int*)pArg1);
    tLocal2.n08 = pmPackedTextureDesc::Depth(pArg1);
    desc->extent = tLocal2;
    desc->arrayLayers = pmPackedTextureDesc::ArrayLayers(pArg1);
    desc->mipLevels = pmPackedTextureDesc::MipLevels((Object_1432B3BC0*)pArg1);
    desc->sampleCount = sub_00000001432E99D0((Object_1432E99D0*)pArg1);
    desc->usage = sub_00000001432E9F40((Object_1432E9F40*)pArg1);
    desc->allowsFormatConversion = sub_00000001432E95B0((Object_1432E95B0*)pArg1);
    desc->disableCompression = sub_00000001432E9620((Object_1432E9620*)pArg1);
    desc->memoryless = (unsigned char)(pArg1->n08 >> 7 & 1);
}
}

struct Source_1409B8030
{
    char _unk0x00[0x10];
    Object_1432B4500 tPacked;           // 0x10
    unsigned char nLayout;              // 0x1C
};
struct Desc_1409B8030
{
    char _unk0x00[0xA];
    unsigned char nLayout;              // 0x0A
};
// Unpacks a texture description and adds the layout that is kept beside it.
// 0x00000001409B8030
void sub_00000001409B8030(void* pUnused, Source_1409B8030* pSource, Object_1432E9D70* pDesc)
{
    pmPackedTextureDesc::Unpack(&pSource->tPacked, pDesc);
    ((Desc_1409B8030*)pDesc)->nLayout = pSource->nLayout;
}
