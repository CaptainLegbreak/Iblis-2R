#include <string.h>

// A version of the library.
struct Version_1408129D0
{
    unsigned int nBuild : 18;
    unsigned int nPatch : 6;
    unsigned int nMinor : 5;
    unsigned int nMajor : 3;
};
extern Version_1408129D0 g_0000000141D0B4F0;   // 0x0000000141D0B4F0

// A stream of bytes.
class Stream_1408165B0
{
public:
    virtual void Slot0();
    virtual unsigned long long Read(void* pBuffer, unsigned long long nSize);   // 0x08
    virtual void Seek(long long nOffset, int nOrigin);   // 0x10
    virtual long long Tell();               // 0x18
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned long long GetRemaining();   // 0x30
};
int sub_00000001408165B0(Stream_1408165B0* pStream, bool bRewind);   // 0x00000001408165B0

// What a baked file begins with: 0x18 bytes.
struct Header_140F02E80
{
    unsigned char nMajor;                   // 0x00
    unsigned char nMinor;                   // 0x01
    unsigned char nPatch;                   // 0x02
    unsigned char nKind;                    // 0x03: 0 for an editor's file, 1 for a baked one
    unsigned int nBuild;                    // 0x04
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
    unsigned int n10;                       // 0x10
    unsigned char a14[4];                   // 0x14

    __forceinline Header_140F02E80() : nMajor(0), nMinor(0), nPatch(0), nKind(0), nBuild(0), n08(0), n0C(0), n10(0) { memset(a14, 0, sizeof(a14)); }
};

// The two versions that are compared, with the parts left out that may differ.
struct Versions_140F02E80
{
    unsigned int nOurs;                     // 0x00
    unsigned int nTheirs;                   // 0x04
};

// How a file has to be made to be loaded as it is.
struct Format_140F02E80
{
    bool b0;                                // 0x00: it needn't be a baked one
    bool b1;                                // 0x01: the major and the minor number may differ
    bool b2;                                // 0x02: the patch number may differ
    bool b3;                                // 0x03: the build number may differ
    bool b4;                                // 0x04
    bool b5;                                // 0x05
    int n8;                                 // 0x08: 0 for text and binary files, 2 for binary ones only

    __forceinline bool AnyVersion() const { return b1 & b2 & b3; }
    // The bits of a version that have to be the same.
    __forceinline unsigned int VersionMask() const
    {
        unsigned int nMask = 0xFFFFFFFF;
        if (!b3)
            return nMask;
        if (!b2)
            nMask = 0xFFFC0000;
        else if (!b1)
            nMask = 0xFF000000;
        return nMask;
    }
    __forceinline bool HasVersion(unsigned int nVersion) const
    {
        Versions_140F02E80 tVersions;
        tVersions.nOurs = tVersions.nTheirs = VersionMask();
        tVersions.nOurs &= *(const unsigned int*)&g_0000000141D0B4F0;
        tVersions.nTheirs &= nVersion;
        return tVersions.nOurs == tVersions.nTheirs;
    }
};

// Reads the version and the kind of a binary file, and goes back to where the stream was. Fails for any other file.
__forceinline bool ReadHeader_140F02E80(Stream_1408165B0* pStream, unsigned int& nVersion, unsigned int& nKind)
{
    const long long nStart = pStream->Tell();
    if (sub_00000001408165B0(pStream, false) != 0xCA)
    {
        pStream->Seek(nStart, 0);
        return false;
    }
    Header_140F02E80 tHeader;
    if (pStream->Read(&tHeader, sizeof(tHeader)) != sizeof(tHeader))
    {
        pStream->Seek(nStart, 0);
        return false;
    }
    nVersion = (((((tHeader.nMajor << 5) | tHeader.nMinor) << 6) | tHeader.nPatch) << 18) | tHeader.nBuild;
    switch (tHeader.nKind)
    {
    case 0:
        nKind = 'TIDE';
        break;
    case 1:
        nKind = 'EKAB';
        break;
    }
    pStream->Seek(nStart, 0);
    return true;
}

// Tells whether a file can be loaded under the given demands, and whether it is a text file.
// The third parameter is never read; the original's callers don't set it.
// 0x0000000140F02E80
bool sub_0000000140F02E80(Stream_1408165B0* pStream, const Format_140F02E80* pFormat, int nUnused, bool* pBinary)
{
    *pBinary = true;
    unsigned int nKind = 0;
    unsigned int nVersion = 0;
    const bool bBinary = ReadHeader_140F02E80(pStream, nVersion, nKind);
    if (pFormat->n8 != 0 && (bool)(pFormat->n8 == 2) != bBinary)
        return false;
    if (!bBinary)
    {
        *pBinary = false;
        return true;
    }
    if (!pFormat->b0 && nKind != 'EKAB')
        return false;
    if (pFormat->AnyVersion())
        return true;
    if (pFormat->HasVersion(nVersion))
        return true;
    return false;
}
