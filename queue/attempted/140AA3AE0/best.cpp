// ReadAdditionalAttributes (Storm SFILE.CPP). Shape from Iblis-Codex's 1.14d body (0x0041B0B0, credit Codex); the
// D2R Storm reads a partial "(attributes)" file too (fewer entries than blocks, or extra flag bits), and falls back to
// a second lookup when the file is missing. Storm's memory goes through the engine allocator.
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

struct ARCHIVEREC;
struct D2StormFileStrc;

struct D2StormBlockStrc
{
    char unk0x00[0x18];
    uint64_t tFileTime;                     // 0x18
    uint32_t nCrc;                          // 0x20
    uint32_t aMd5[4];                       // 0x24
    char unk0x34[0x38 - 0x34];
};

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(size_t nSize, size_t nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

D2AllocatorStrc* sub_0000000140B3AC60();   // 0x0000000140B3AC60
int sub_0000000140AA7400(ARCHIVEREC* pArchive, const char* szFileName, int nScope, D2StormFileStrc** phFile);   // 0x0000000140AA7400
int sub_0000000140AA47C0(ARCHIVEREC* pArchive, const char* szFileName, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pArg7, int nArg8);   // 0x0000000140AA47C0
uint32_t sub_0000000140AA6470(D2StormFileStrc* hFile);   // 0x0000000140AA6470
int sub_0000000140AA78D0(D2StormFileStrc* hFile, void* pBuffer, uint32_t nSize, uint32_t* pRead, void* pOverlapped, int nArg6, void* pArg7);   // 0x0000000140AA78D0
void sub_0000000140AA5FB0(D2StormFileStrc* hFile);   // 0x0000000140AA5FB0

// 0x0000000140AA3AE0
int ReadAdditionalAttributes(ARCHIVEREC* pArchive, D2StormBlockStrc* pBlockTable, uint32_t nCount)
{
    int bResult = 0;
    D2StormFileStrc* hFile;
    if (!sub_0000000140AA7400(pArchive, "(attributes)", 0, &hFile))
    {
        int nError = sub_0000000140AA47C0(pArchive, "(attributes)", 0, nullptr, nullptr, nullptr, nullptr, 0);
        if (nError == 3)
            nError = 0;
        bResult = nError == 0;
        return bResult;
    }

    const size_t nSize = sub_0000000140AA6470(hFile);
    if (nSize > (uint32_t)(nCount << 9) + (size_t)8)
        return 0;

    uint8_t* pData = (uint8_t*)sub_0000000140B3AC60()->Alloc(nSize, 16);
    if (sub_0000000140AA78D0(hFile, pData, (uint32_t)nSize, nullptr, nullptr, 0, nullptr) && (uint32_t)nSize >= 8)
    {
        uint32_t dwFlags = ((uint32_t*)pData)[1];
        uint8_t* pCursor = pData + 8;
        const uint32_t bChecksum = dwFlags & 1;
        const uint32_t bTime = dwFlags & 2;
        const uint32_t bDigest = dwFlags & 4;
        uint32_t nEntrySize = bChecksum * 4;
        if (bTime)
            nEntrySize += 8;
        if (bDigest)
            nEntrySize += 16;

        const uint32_t nExpected = nEntrySize * nCount + 8;
        if ((uint32_t)nSize != nExpected)
        {
            dwFlags &= ~7u;
            if ((uint32_t)nSize > nExpected)
            {
                if (!dwFlags)
                    goto cleanup;
            }
            else
            {
                if (dwFlags)
                    goto cleanup;
                nCount = ((uint32_t)nSize - 8) / nEntrySize;
                if (((uint32_t)nSize - 8) % nEntrySize)
                    goto cleanup;
            }
        }

        if (bChecksum)
        {
            for (uint32_t i = 0; i < nCount; ++i, pCursor += 4)
                pBlockTable[i].nCrc = *(uint32_t*)pCursor;
        }
        if (bTime)
        {
            for (uint32_t i = 0; i < nCount; ++i, pCursor += 8)
                pBlockTable[i].tFileTime = *(uint64_t*)pCursor;
        }
        bResult = 1;
        if (bDigest)
        {
            for (uint32_t i = 0; i < nCount; ++i, pCursor += 16)
            {
                uint32_t* pDigest = pBlockTable[i].aMd5;
                const uint32_t* pSource = (const uint32_t*)pCursor;
                pDigest[0] = pSource[0];
                pDigest[1] = pSource[1];
                pDigest[2] = pSource[2];
                pDigest[3] = pSource[3];
            }
        }
    }

cleanup:
    sub_0000000140B3AC60()->Free(pData);
    sub_0000000140AA5FB0(hFile);
    return bResult;
}
