// 0x0000000141055330  reads and checks a PKMM file header from a stream, then loads the rest of the file.

extern "C" long _InterlockedIncrement(volatile long* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Stream_141055330
{
    virtual void vf00() = 0;
    virtual long long Read(void* pBuffer, long long nSize) = 0;   // 0x08
};

struct Owner_141054FC0
{
    void Clear();   // 0x0000000141054FC0
    void* pVtbl;                     // 0x00
    volatile long nRefs;             // 0x08
    int unk0x0C;                     // 0x0C
    int nVersion;                    // 0x10
};

struct Ref_141055330
{
    Owner_141054FC0* pObj;
    Ref_141055330(Owner_141054FC0* p) : pObj(p) { _InterlockedIncrement(&p->nRefs); }
    Ref_141055330(const Ref_141055330& other);
    ~Ref_141055330();
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

void sub_0000000140795160(unsigned int* pFlags, void* p2, ...);   // 0x0000000140795160
bool sub_000000014105D200(Ref_141055330 ref, Stream_141055330* pStream, unsigned char* pHeader, int nVersion, unsigned int* pFlags);   // 0x000000014105D200

// 0x0000000141055330
bool sub_0000000141055330(Owner_141054FC0* pFile, Stream_141055330* pStream, unsigned int* pFlags)
{
    unsigned char header[8] = {};
    if (pStream->Read(header, 8) == 8)
    {
        int nVersion = g_0000000141E75CBC;
        pFile->nVersion = nVersion;
        if (header[0] == 1)
        {
            if (sub_000000014105D200(Ref_141055330(pFile), pStream, header, nVersion, pFlags))
                return true;
        }
        else
        {
            sub_0000000140795160(pFlags, (void*)"Unsupported PKMM file version: v%d, expecting v%d", header[0], 1);
        }
    }
    else
    {
        sub_0000000140795160(pFlags, (void*)"Failed reading PKMM file header");
    }
    pFile->Clear();
    return false;
}
