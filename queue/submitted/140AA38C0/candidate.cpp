// The Debug build's source for this function (Iblis-2R-Debug 0x1434F4330) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1434F0120 {
static __forceinline int sub_00000001434F0120(int index, int structSize)
{
    return (unsigned int)index % (int)(0x100000000 / (long long)(unsigned long long)(unsigned int)structSize);
}

}
namespace dbg_1434F0170 {
static __forceinline int sub_00000001434F0120(int a0, int a1) { return dbg_1434F0120::sub_00000001434F0120(a0, a1); }

static __forceinline int sub_00000001434F0170(int index)
{
    return sub_00000001434F0120(index, 16);
}

}
namespace dbg_1434F9950 {
struct Object_1434F9950;
struct Object_1434F9950
{
    unsigned char n00;                  // 0x00
};

unsigned int* sub_0000000140AA5090();   // 0x0000000140AA5090
static __forceinline void* Call_sub_0000000140AA5090() { return (void*)sub_0000000140AA5090(); }

extern char g_00000001415C0090[];   // 0x00000001415C0090
extern char g_00000001415C0190[];   // 0x00000001415C0190

static __forceinline void sub_00000001434F9950(unsigned long long filename, void* hashTypes, void* results, unsigned char preserveSeparators)
{
    int nLocal1 = 0;
    for (; nLocal1 < 3; ++nLocal1)
    {
        ((int*)results)[nLocal1] = 0x7FED7FED;
    }
    if (!filename)
    {
        return;
    }
    void* sfilestatic = Call_sub_0000000140AA5090();
    int nLocal3 = 0;
    int adjust[4];
    long long hashLookup[3];
    for (; nLocal3 < 3; ++nLocal3)
    {
        adjust[nLocal3] = -0x11111112;
        hashLookup[nLocal3] = (long long)((int*)sfilestatic + (((int*)hashTypes)[nLocal3] << 8));
    }
    void* inputNormalize = preserveSeparators ? g_00000001415C0190 : g_00000001415C0090;
    while ((char)((Object_1434F9950*)filename)->n00)
    {
        unsigned char ch = ((unsigned char*)inputNormalize)[(unsigned int)((Object_1434F9950*)filename)->n00];
        ++filename;
        int nLocal8 = 0;
        for (; nLocal8 < 3; ++nLocal8)
        {
            ((int*)results)[nLocal8] = ((int*)results)[nLocal8] + adjust[nLocal8] ^ ((int*)((void*)hashLookup[nLocal8]))[(unsigned int)ch];
            adjust[nLocal8] += ch + ((int*)results)[nLocal8] + (adjust[nLocal8] << 5) + 3;
        }
    }
}

}
struct ARCHIVEREC;
struct Object_1434F4330_1;
struct Object_1434F4330_2;
struct HASHENTRY;
struct HASHENTRY
{
    int an00[1];                            // 0x00
    char _unk0x04[0x4];
    unsigned short languageId;              // 0x08
    unsigned char platformId;               // 0x0A
    unsigned char flags;                    // 0x0B
    unsigned int block;                              // 0x0C
};
struct Object_1434F4330_2
{
    int an00[1];                            // 0x00
    char _unk0x04[0xC];
};
struct Object_1434F4330_1
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    char _unk0x0C[0x4];
};
struct ARCHIVEREC
{
    char _unk0x00[0x150];
    int n150;                               // 0x150
    char _unk0x154[0x154];
    int openFlags;                          // 0x2A8
    int hashcount_original;                 // 0x2AC
    char _unk0x2B0[0x20];
    HASHENTRY* hashtable;                   // 0x2D0
    HASHENTRY* hashtable_end;               // 0x2D8
};

static __forceinline int sub_00000001434F0170(int a0) { return dbg_1434F0170::sub_00000001434F0170(a0); }
static __forceinline void sub_00000001434F9950(void* a0, void* a1, void* a2, unsigned char a3) { dbg_1434F9950::sub_00000001434F9950((unsigned long long)(unsigned long long)a0, (void*)a1, (void*)a2, (unsigned char)a3); }

// 0x0000000140AA38C0
int sub_0000000140AA38C0(ARCHIVEREC* archive, void* filename, int flags, unsigned short languageId, unsigned char platformId, int* deleted)
{
    bool bPermissive = (archive->openFlags & 0x20000) != 0;
    bool bPreserveSeparators = (flags & 0x10000) != 0;
    Object_1434F4330_1 hashType;
    hashType.n00 = 0;
    hashType.n04 = 1;
    hashType.n08 = 2;
    Object_1434F4330_2 hashValue;
    sub_00000001434F9950(filename, &hashType, &hashValue, bPreserveSeparators);
    int use_hashcount = bPermissive ? archive->hashcount_original : archive->n150;
    unsigned int index = hashValue.an00[0] & use_hashcount - 1;
    unsigned int firstindex = index;
    unsigned int found = 0xFFFFFFFF;
    while (true)
    {
        unsigned int hash_idx = sub_00000001434F0170(index);
        HASHENTRY* entry = &archive->hashtable[(unsigned long long)hash_idx];
        if (entry < archive->hashtable || entry >= archive->hashtable_end)
            return -1;
        if (entry->block == -1)
            break;
        if (entry->an00[0] == hashValue.an00[1] && entry->an00[1] == hashValue.an00[2] && entry->block != -2)
        {
            if (entry->languageId == languageId && entry->platformId == platformId)
            {
                found = index;
                break;
            }
            if ((!entry->languageId || entry->languageId == languageId) && (!entry->platformId || entry->platformId == platformId))
                found = index;
        }
        index = index + 1 & use_hashcount - 1;
        if (index == firstindex)
            break;
    }
    if (found != -1)
    {
        if (bPermissive)
            found = sub_00000001434F0170(found);
        else if (deleted)
            *deleted = archive->hashtable[(unsigned long long)found].flags & 1 ? 1 : 0;
    }
    return found;
}
