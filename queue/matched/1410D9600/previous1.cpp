// 0x00000001410D9600  reads and checks a PKMM file header from a stream, then loads the rest of the file.

extern "C" long _InterlockedIncrement(volatile long* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Stream_1410D9600
{
    virtual void vf00() = 0;
    virtual long long Read(void* pBuffer, long long nSize) = 0;   // 0x08
};

struct PkmmFile_1410D9600
{
    void* pVtbl;                     // 0x00
    volatile long nRefs;             // 0x08
    int unk0x0C;                     // 0x0C
    int nVersion;                    // 0x10
};

struct Ref_1410D9600
{
    PkmmFile_1410D9600* pObj;
    Ref_1410D9600(PkmmFile_1410D9600* p) : pObj(p) { _InterlockedIncrement(&p->nRefs); }
    Ref_1410D9600(const Ref_1410D9600& other);
    ~Ref_1410D9600();
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280
bool sub_00000001410E14D0(Ref_1410D9600 ref, Stream_1410D9600* pStream, unsigned char* pHeader, int nVersion, unsigned int* pFlags);   // 0x00000001410E14D0
void sub_00000001410D9290(PkmmFile_1410D9600* pFile);   // 0x00000001410D9290

// 0x00000001410D9600
bool sub_00000001410D9600(PkmmFile_1410D9600* pFile, Stream_1410D9600* pStream, unsigned int* pFlags)
{
    unsigned char header[8] = {};
    if (pStream->Read(header, 8) == 8)
    {
        int nVersion = g_0000000141F64F2C;
        pFile->nVersion = nVersion;
        if (header[0] == 1)
        {
            if (sub_00000001410E14D0(Ref_1410D9600(pFile), pStream, header, nVersion, pFlags))
                return true;
        }
        else
        {
            sub_0000000140806280(pFlags, (void*)"Unsupported PKMM file version: v%d, expecting v%d", header[0], 1);
        }
    }
    else
    {
        sub_0000000140806280(pFlags, (void*)"Failed reading PKMM file header");
    }
    sub_00000001410D9290(pFile);
    return false;
}
