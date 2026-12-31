// The Debug build's source for this function (Iblis-2R-Debug 0x1434F4830) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "intrin.h"
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001405462D0
// iblis: differs the debug build's source gives it this prototype
namespace dbg_140343B80 {
struct Object_14121A0E0;
struct Object_14121A0E0
{
    int n00;                            // 0x00
};

static __forceinline int sub_0000000140343B80(void* pArg1, Object_14121A0E0* pArg2, int nArg3)
{
    int nLocal1 = 0;
    nLocal1 -= pArg2->n00;
    int nLocal2 = nLocal1;
    int nLocal3 = _InterlockedExchangeAdd((volatile long*)pArg1, nLocal2);
    int nLocal4 = nLocal3;
    return nLocal4;
}

}
namespace dbg_142A22320 {
static __forceinline int sub_0000000140343B80(void* a0, void* a1, int a2) { return dbg_140343B80::sub_0000000140343B80((void*)a0, (dbg_140343B80::Object_14121A0E0*)a1, a2); }

static __forceinline int sub_0000000142A22320(void* pArg1, int nArg2)
{
    int nLocal1 = 1;
    return sub_0000000140343B80(pArg1, &nLocal1, 5);
}

}
namespace dbg_14378F7A0 {
static __forceinline void sub_000000014378F7A0(void* pArg1)
{
}

}
namespace dbg_14378F680 {
static __forceinline void sub_000000014378F7A0(void* a0) { dbg_14378F7A0::sub_000000014378F7A0((void*)a0); }

static __forceinline void sub_000000014378F680(void* m)
{
    if (0 != 0)
        sub_000000014378F7A0(m);
}

}
namespace dbg_14033AB80 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

    ~Slot_140AAD6B0() noexcept(false);
};

struct List_140AAD6B0
{
    char unk0x00[0x18];

    ~List_140AAD6B0();
};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_14378F680::sub_000000014378F680((void*)this); }
};

struct Owner_140AAD6B0
{
    Table_140AAD6B0 tTable;

    ~Owner_140AAD6B0();
};

__forceinline Owner_140AAD6B0::~Owner_140AAD6B0()
{
}

}
namespace dbg_1434FDFA0 {
struct Object_140904910;
struct Object_140904910_1;
struct Object_140904910
{
    Object_140904910_1* p00;            // 0x00
    long long n08;                      // 0x08
};
struct Object_140904910_1
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
};

int sub_0000000140903B90(long long);

static __forceinline void* sub_00000001434FDFA0(Object_140904910* pArg1, int nArg2)
{
    if (sub_0000000140903B90(pArg1->n08))
    {
        return (void*)(pArg1->n08 & 0xFFFFFFFFFFFFFFFEULL);
    }
    if (nArg2 < 0)
    {
        nArg2 = (int)(long long)((char*)pArg1 - (char*)pArg1->p00->p08);
    }
    return (void*)(pArg1->n08 + (long long)nArg2);
}

}
namespace dbg_1434FE350 {
struct Object_1434FE350;
struct Object_1434FE350_1;
struct Object_1434FE350_1
{
    char _unk0x00[0x8];
    void* p08;                              // 0x08
};
struct Object_1434FE350
{
    Object_1434FE350_1* p00;                // 0x00
    void* p08;                              // 0x08
};

static __forceinline void* sub_00000001434FDFA0(void* a0, int a1) { return (void*)dbg_1434FDFA0::sub_00000001434FDFA0((dbg_1434FDFA0::Object_140904910*)a0, a1); }

static __forceinline void sub_00000001434FE350(Object_1434FE350* pArg1)
{
    if (!pArg1->p00)
        return;
    *(Object_1434FE350_1**)sub_00000001434FDFA0(pArg1, -1) = pArg1->p00;
    pArg1->p00->p08 = pArg1->p08;
    pArg1->p00 = nullptr;
    pArg1->p08 = nullptr;
}

}
namespace dbg_1434FB6C0 {
static __forceinline void sub_00000001434FE350(void* a0) { dbg_1434FE350::sub_00000001434FE350((dbg_1434FE350::Object_1434FE350*)a0); }

static __forceinline void sub_00000001434FB6C0(void* pArg1) noexcept
{
    sub_00000001434FE350(pArg1);
}

}
namespace dbg_1434FE4D0 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

    ~Slot_140AAD6B0() noexcept(false);
};

struct List_140AAD6B0
{
    char unk0x00[0x18];

    ~List_140AAD6B0();
};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_1434FE350::sub_00000001434FE350((dbg_1434FE350::Object_1434FE350*)this); }
};

struct Owner_140AAD6B0
{
    Table_140AAD6B0 tTable;

    ~Owner_140AAD6B0();
};

__forceinline Owner_140AAD6B0::~Owner_140AAD6B0()
{
}

}
namespace dbg_1434FB720 {
struct Object_1434FB720;
struct Object_1434FB720
{
    unsigned char n00;                  // 0x00
};

static __forceinline void sub_00000001434FB6C0(void* a0) { dbg_1434FB6C0::sub_00000001434FB6C0((void*)a0); }
static __forceinline void sub_00000001434FE4D0(void* a0) { ((dbg_1434FE4D0::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }

static __forceinline void sub_00000001434FB720(Object_1434FB720* pArg1) noexcept
{
    sub_00000001434FE4D0(pArg1);
    sub_00000001434FB6C0(&pArg1->n00);
}

}
namespace dbg_1434FA260 {
static __forceinline void sub_00000001434FA260(void* pArg1, void* pArg2, unsigned char nArg3)
{
}

}
namespace dbg_1434FF1D0 {
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class sub_00000001434FF1D0_Adapter
{
public:
    void Deallocate(void* pMemory);
};

__forceinline void sub_00000001434FF1D0_Adapter::Deallocate(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

}
namespace dbg_1434FE7D0 {
struct Object_140335A20;
struct Object_140335A20
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    unsigned long long n10;                 // 0x10
};

static __forceinline void sub_00000001434FF1D0(void* a0, void* a1) { ((dbg_1434FF1D0::sub_00000001434FF1D0_Adapter*)a0)->Deallocate((void*)a1); }

static __forceinline void sub_00000001434FE7D0(Object_140335A20* pArg1)
{
    if (!(pArg1->n10 >> 63 & 1))
    {
        sub_00000001434FF1D0(pArg1, pArg1->p00);
        pArg1->p00 = nullptr;
    }
}

}
namespace dbg_1434FE8F0 {
struct Object_1431788C0;
struct Object_1431788C0
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_00000001434FA260(void* a0, void* a1, unsigned char a2) { dbg_1434FA260::sub_00000001434FA260((void*)a0, (void*)a1, (unsigned char)a2); }
static __forceinline void sub_00000001434FE7D0(void* a0) { dbg_1434FE7D0::sub_00000001434FE7D0((dbg_1434FE7D0::Object_140335A20*)a0); }

static __forceinline void sub_00000001434FE8F0(Object_1431788C0* pArg1)
{
    unsigned char nLocal1;
    sub_00000001434FA260(pArg1->p00, (void**)pArg1->p00 + (pArg1->n08), nLocal1);
    sub_00000001434FE7D0(pArg1);
}

}
namespace dbg_1434FB930 {
static __forceinline void sub_00000001434FE8F0(void* a0) { dbg_1434FE8F0::sub_00000001434FE8F0((dbg_1434FE8F0::Object_1431788C0*)a0); }

static __forceinline void sub_00000001434FB930(void* pArg1) noexcept
{
    sub_00000001434FE8F0(pArg1);
}

}
namespace dbg_1434FE2A0 {
struct Object_1434FE2A0;
struct Object_1434FE2A0
{
    virtual void* Slot0(int);
    void* p08;                              // 0x08
    int n10;                                // 0x10
};

namespace IORefcount { void Release(Object_1434FE2A0* pArg1); }

static __forceinline void IORefcount::Release(Object_1434FE2A0* pArg1)
{
    void* next = pArg1->p08;
    int nLocal2 = pArg1->n10 - 1;
    pArg1->n10 = nLocal2;
    if (nLocal2 == 0)
    {
        Object_1434FE2A0* pLocal3 = pArg1;
        void* pLocal4;
        if (pLocal3)
            pLocal4 = pLocal3->Slot0(1);
        else
            pLocal4 = nullptr;
    }
    if (next)
        IORefcount::Release((Object_1434FE2A0*)next);
}

}
namespace dbg_1434F06B0 {
struct IAllocator_415AEB00;
struct Object_1434FE2A0;
struct Object_1434F06B0;
struct Object_1434F06B0
{
    char _unk0x00[0x10];
    unsigned char n10;                  // 0x10
    char _unk0x11[0x7];
    unsigned char n18;                  // 0x18
    char _unk0x19[0x10F];
    void* p128;                         // 0x128
    char _unk0x130[0x40];
    unsigned char n170;                 // 0x170
    char _unk0x171[0x147];
    void* p2B8;                         // 0x2B8
    void* p2C0;                         // 0x2C0
    char _unk0x2C8[0x8];
    void* p2D0;                         // 0x2D0
};
struct Interface_1434F06B0
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};
struct Interface_1434F06B0_1
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};
struct Interface_1434F06B0_2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

namespace blz {
struct mutex
{
    __forceinline ~mutex() { ((dbg_14033AB80::Owner_140AAD6B0*)this)->~Owner_140AAD6B0(); }
    void* _unk0x00[1];
};
}
static __forceinline void sub_00000001434FB720(void* a0) { dbg_1434FB720::sub_00000001434FB720((dbg_1434FB720::Object_1434FB720*)a0); }
static __forceinline void sub_00000001434FB930(void* a0) { dbg_1434FB930::sub_00000001434FB930((void*)a0); }
namespace IORefcount {
static __forceinline void Release(Object_1434FE2A0* a0) { dbg_1434FE2A0::IORefcount::Release((dbg_1434FE2A0::Object_1434FE2A0*)a0); }
}
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

static __forceinline void sub_00000001434F06B0(Object_1434F06B0* pArg1) noexcept
{
    if (pArg1->p128)
    {
        IORefcount::Release((Object_1434FE2A0*)pArg1->p128);
        pArg1->p128 = 0;
    }
    void* pLocal1 = bc::sub_0000000140B3AC60();
    ((Interface_1434F06B0*)pLocal1)->vf4(pArg1->p2B8);
    void* pLocal2 = bc::sub_0000000140B3AC60();
    ((Interface_1434F06B0_1*)pLocal2)->vf4(pArg1->p2C0);
    void* pLocal3 = bc::sub_0000000140B3AC60();
    ((Interface_1434F06B0_2*)pLocal3)->vf4(pArg1->p2D0);
    sub_00000001434FB930(&pArg1->n170);
    ((blz::mutex*)(&pArg1->n18))->blz::mutex::~mutex();
    ((blz::mutex*)(&pArg1->n10))->blz::mutex::~mutex();
    sub_00000001434FB720(pArg1);
}

}
namespace dbg_1434FCEE0 {
static __forceinline void sub_00000001434F06B0(void* a0) { dbg_1434F06B0::sub_00000001434F06B0((dbg_1434F06B0::Object_1434F06B0*)a0); }

static __forceinline void* sub_00000001434FCEE0(void* pObject, unsigned int nFlags)
{
    sub_00000001434F06B0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x318);
    }

    return pObject;
}

}
namespace dbg_1434F07F0 {
struct Object_1434F07F0;
struct Object_1434F07F0
{
    char _unk0x00[0x20];
    unsigned char n20;                  // 0x20
};

static __forceinline int sub_0000000142A22320(void* a0, int a1) { return dbg_142A22320::sub_0000000142A22320((void*)a0, a1); }
static __forceinline void* sub_00000001434FCEE0(void* a0, int a1) { return (void*)dbg_1434FCEE0::sub_00000001434FCEE0((void*)a0, (unsigned int)a1); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

static __forceinline void sub_00000001434F07F0(Object_1434F07F0* pArg1)
{
    if (!pArg1)
    {
        return;
    }
    if (!sub_0000000142A22320(&pArg1->n20, 0))
    {
        if (true)
        {
            LogRelease("SFileTraceFileInternal", 2, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\Storm\\Archive\\src\\MPQ\\SFile.cpp", 0x9B7, "  deleting archive %p", pArg1);
        }
        void* pLocal1 = pArg1;
        void* pLocal2;
        if (pLocal1)
        {
            pLocal2 = sub_00000001434FCEE0(pLocal1, 1);
            return;
        }
        pLocal2 = 0;
    }
}
#undef LogRelease
}
namespace dbg_1434F19F0 {
static __forceinline void sub_00000001434F07F0(void* a0) { dbg_1434F07F0::sub_00000001434F07F0((dbg_1434F07F0::Object_1434F07F0*)a0); }

static __forceinline int sub_00000001434F19F0(void* archive)
{
    if (!archive)
        return 0;
    sub_00000001434F07F0(archive);
    return 1;
}

}
namespace dbg_1437D6850 {
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);

extern "C" unsigned long g_000000014B0EAFB8;

__declspec(thread) unsigned long gnLastError;

static __forceinline void SErrSetLastError(unsigned long nError)
{
    gnLastError = nError;
    SetLastError(nError);
}

}
namespace dbg_1434EB640 {
#define BC_ASSERT_FAIL(text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_00000001434F19F0(void* a0) { return dbg_1434F19F0::sub_00000001434F19F0((void*)a0); }
int sub_0000000140AA47C0(void*, char const*, void*, void*, void*, void*, void*, int);   // 0x0000000140AA47C0
static __forceinline int Call_sub_0000000140AA47C0(void* a0, void* a1, int a2, void* a3, void* a4, void* a5, void* a6, int a7) { return (int)sub_0000000140AA47C0((void*)a0, (char const*)a1, (void*)(unsigned long long)a2, (void*)a3, (void*)a4, (void*)a5, (void*)a6, a7); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))
static __forceinline void SErrSetLastError(unsigned long a0) { dbg_1437D6850::SErrSetLastError((unsigned long)a0); }

static __forceinline int sub_00000001434EB640(void* archivehandle, char* pArg2, int flags, void** existsInArchive)
{
    int intrn_valresult = 0;
    while (true)
    {
        if (!pArg2)
        {
            BC_ASSERT_FAIL("filename");
            break;
        }
        if (!*pArg2)
        {
            BC_ASSERT_FAIL("*filename");
            break;
        }
        intrn_valresult = 1;
        break;
    }
    if (intrn_valresult == 0)
    {
        SErrSetLastError(87);
        return 0;
    }
    if (0 != 1)
        LogRelease((char const*)"SFileTraceFileInternal", 2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\Storm\\Archive\\src\\MPQ\\SFile.cpp", 0xF2A, (char const*)"SFileFileExistsEx(%p, \"%s\", 0x%x, )", archivehandle, pArg2, flags);
    void* archiveptr = nullptr;
    if (existsInArchive)
        *existsInArchive = nullptr;
    int exists = Call_sub_0000000140AA47C0(archivehandle, pArg2, flags, nullptr, existsInArchive ? &archiveptr : nullptr, nullptr, nullptr, 0);
    if (exists == 3)
        exists = 0;
    if (existsInArchive && archiveptr)
    {
        *existsInArchive = archiveptr;
        sub_00000001434F19F0(archiveptr);
    }
    return exists;
}
#undef BC_ASSERT_FAIL
#undef BC_ASSERT
#undef LogRelease
}
namespace dbg_1434EE010 {
int sub_0000000140AA78D0(void*, void*, unsigned int, unsigned int*, void*, int, void*);   // 0x0000000140AA78D0
static __forceinline int Call_sub_0000000140AA78D0(void* a0, void* a1, unsigned int a2, void* a3, void* a4, int a5, void* a6) { return (int)sub_0000000140AA78D0((void*)a0, (void*)a1, (unsigned int)a2, (unsigned int*)a3, (void*)a4, a5, (void*)a6); }

static __forceinline int SFileReadFile(void* handle, void* buffer, int bytestoread, void* bytesread, void* overlapped)
{
    return Call_sub_0000000140AA78D0(handle, buffer, bytestoread, bytesread, overlapped, 0, nullptr);
}

}
namespace dbg_14350A2E0 {
namespace MD5 { void Set(void* pArg1, int nArg2, int nArg3, int nArg4, int d); }

static __forceinline void MD5::Set(void* pArg1, int nArg2, int nArg3, int nArg4, int d)
{
    ((int*)pArg1)[0] = nArg2;
    ((int*)pArg1)[1] = nArg3;
    ((int*)pArg1)[2] = nArg4;
    ((int*)pArg1)[3] = d;
}

}
namespace dbg_14350A390 {
namespace MD5 {
static __forceinline void Set(void* a0, int a1, int a2, int a3, int a4) { dbg_14350A2E0::MD5::Set((void*)a0, a1, a2, a3, a4); }
}

static __forceinline void* sub_000000014350A390(void* pArg1, void* copy)
{
    MD5::Set(pArg1, ((int*)copy)[0], ((int*)copy)[1], ((int*)copy)[2], ((int*)copy)[3]);
    return pArg1;
}

}
struct IAllocator_415AEB00;
struct Object_1434EC3C0;
struct Object_1434F4830;
struct Object_1434F4830_1;
struct Object_1434F4830_2;
struct Object_1434F4830_3;
struct Object_1434F4830_4;
struct Object_1434F4830
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    unsigned char n08;                  // 0x08
    char _unk0x09[0x7];
    unsigned char n10;                  // 0x10
};
struct Object_1434F4830_1
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
    int n20;                            // 0x20
    char _unk0x24[0x14];
};
struct Object_1434F4830_2
{
    long long _unk0x00[1];
};
struct Object_1434F4830_4
{
    char _unk0x00[56];
};
struct Object_1434F4830_3
{
    char _unk0x00[0x24];
    Object_1434F4830_4 a24[1];
};
struct Interface_1434F4830
{
    virtual void vf0();
    virtual void* vf1(unsigned long long, int);
};
struct Interface_1434F4830_1
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

int sub_0000000140AA5FB0(void*);   // 0x0000000140AA5FB0
// iblis: differs the debug build's source gives it this prototype
static __forceinline int sub_00000001434EB640(void* a0, char* a1, int a2, void** a3) { return dbg_1434EB640::sub_00000001434EB640((void*)a0, (char*)a1, a2, (void**)a3); }
unsigned int sub_0000000140AA6470(void*);   // 0x0000000140AA6470
// iblis: differs the debug build's source gives it this prototype
// non-original: noalias, because the link had the body and saw that it changes nothing the caller reads
// iblis: differs the debug build's source gives it this prototype
__declspec(noalias) int sub_0000000140AA7400(void*, char const*, unsigned int, void**);   // 0x0000000140AA7400
// iblis: differs the debug build's source gives it this prototype
static __forceinline int Call_sub_0000000140AA7400(void* a0, void* a1, int a2, void* a3) { return (int)sub_0000000140AA7400((void*)a0, (char const*)a1, (unsigned int)a2, (void**)a3); }
static __forceinline int SFileReadFile(void* a0, void* a1, int a2, void* a3, void* a4) { return dbg_1434EE010::SFileReadFile((void*)a0, (void*)a1, a2, (void*)a3, (void*)a4); }
static __forceinline void* sub_000000014350A390(void* a0, void* a1) { return (void*)dbg_14350A390::sub_000000014350A390((void*)a0, (void*)a1); }
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

// 0x0000000140AA3AE0
int ReadAdditionalAttributes(void* archive, Object_1434F4830_3* pBlockTbl, unsigned int dwBlockTblEntries)
{
    int ret = 0;
    void* hfile;
    if (!Call_sub_0000000140AA7400(archive, (void*)"(attributes)", 0, &hfile))
    {
        return !sub_00000001434EB640(archive, (char*)"(attributes)", 0, 0);
    }
    unsigned int len = sub_0000000140AA6470(hfile);
    if ((unsigned long long)len > (unsigned long long)(dwBlockTblEntries * 512) + 8)
    {
        return 0;
    }
    void* pLocal4 = bc::sub_0000000140B3AC60();
    void* pBuf = ((Interface_1434F4830*)pLocal4)->vf1((unsigned long long)len, 16);
    if (SFileReadFile(hfile, pBuf, len, 0, 0))
    {
        unsigned int expect;
        if (len >= (expect = 8))
        {
            Object_1434F4830* p = (Object_1434F4830*)pBuf;
            int attrib = p->n04;
            p = (Object_1434F4830*)(&((char*)p)[expect]);
            unsigned int perBlockExpect = 0;
            if (attrib & 1)
            {
                perBlockExpect = (unsigned int)((unsigned long long)perBlockExpect + 4);
            }
            if (attrib & 2)
            {
                perBlockExpect = (unsigned int)((unsigned long long)perBlockExpect + 8);
            }
            if (attrib & 4)
            {
                perBlockExpect = (unsigned int)((unsigned long long)perBlockExpect + 16);
            }
            if (len == (expect += dwBlockTblEntries * perBlockExpect))
            {
                ret = 1;
            }
            else
            {
                if (len > expect && attrib & 0xFFFFFFF8)
                {
                    ret = 1;
                }
                else
                {
                    if (len < expect && !(attrib & 0xFFFFFFF8) && !((len - 8) % perBlockExpect))
                    {
                        dwBlockTblEntries = (len - 8) / perBlockExpect;
                        ret = 1;
                    }
                }
            }
            if (ret)
            {
                if (attrib & 1)
                {
                    unsigned int nLocal11 = 0;
                    for (; nLocal11 < dwBlockTblEntries; ++nLocal11, p = (Object_1434F4830*)(&p->n04))
                    {
                        ((Object_1434F4830_1*)pBlockTbl)[nLocal11].n20 = p->n00;
                    }
                }
                if (attrib & 2)
                {
                    unsigned int nLocal12 = 0;
                    for (; nLocal12 < dwBlockTblEntries; ++nLocal12, p = (Object_1434F4830*)(&p->n08))
                    {
                        *(Object_1434F4830_2*)&((Object_1434F4830_1*)pBlockTbl)[nLocal12].p18 = *(Object_1434F4830_2*)&*(long long*)((char*)p + 0);
                    }
                }
                if (attrib & 4)
                {
                    unsigned int nLocal13 = 0;
                    for (; nLocal13 < dwBlockTblEntries; ++nLocal13, p = (Object_1434F4830*)(&p->n10))
                    {
                        sub_000000014350A390(&pBlockTbl->a24[nLocal13], p);
                    }
                }
            }
        }
    }
    void* pLocal14 = bc::sub_0000000140B3AC60();
    ((Interface_1434F4830_1*)pLocal14)->vf4(pBuf);
    sub_0000000140AA5FB0(hfile);
    return ret;
}
