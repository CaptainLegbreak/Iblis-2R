extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);         // 0x00000001414E2C00
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(memcpy, memset, strlen)
extern "C" int isprint(int c);   // 0x00000001414F2420

struct Stream_BD26C0;

unsigned long sub_0000000140B57AD0(Stream_BD26C0* p, const char* format, ...);                 // 0x0000000140B57AD0
int SStrPrintf(char* szBuffer, unsigned __int64 nBufferSize, const char* szFormat, ...);       // 0x0000000140B57420

typedef unsigned long (*LogLineProc)(Stream_BD26C0* p, const char* format, ...);

static inline void SStrCopySafe(char* szDest, const char* szSource, unsigned long long nSize)
{
    if (nSize == 0)
    {
        return;
    }
    const unsigned long long nSourceLength = strlen(szSource);
    const unsigned long long nLength = nSourceLength < nSize - 1 ? nSourceLength : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

// Writes memory as lines of 16 bytes, in hexadecimal and as text. A line above them can mark the byte that was asked for.
// 0x0000000140B599C0
void sub_0000000140B599C0(LogLineProc, Stream_BD26C0* pStream, const unsigned char* pAddress, unsigned int nBytes, int bAlignLines,
    int bWriteAddressMarker, int bStopOnReadError)
{
    const LogLineProc pfnLogLine = sub_0000000140B57AD0;
    unsigned int nLines = nBytes / 16;
    const unsigned int nOffset = (unsigned int)((unsigned long long)pAddress % 16);
    unsigned int nMarkerOffset = 0;
    if (bAlignLines && nOffset)
    {
        pAddress -= nOffset;
        ++nLines;
        nMarkerOffset = nOffset;
    }

    if (bWriteAddressMarker)
    {
        char szMarker[87];
        memset(szMarker, ' ', sizeof(szMarker));
        szMarker[86] = 0;
        memcpy(szMarker, "* = addr", 8);
        char* psz = szMarker + 18;
        psz += nMarkerOffset * 3 + nMarkerOffset / 4;
        psz[0] = '*';
        psz[1] = '*';
        psz = szMarker + 70;
        psz += nMarkerOffset;
        psz[0] = '*';
        pfnLogLine(pStream, "%s", szMarker);
    }

    for (; nLines > 0; --nLines)
    {
        char szLine[87];
        char* psz = szLine;
        psz += (unsigned int)SStrPrintf(psz, sizeof(szLine) - (psz - szLine), "%p: ", pAddress);
        unsigned char aBytes[16];
        __try
        {
            memcpy(aBytes, pAddress, 16);
        }
        __except (1)
        {
            SStrCopySafe(psz, "<can't read from this address>", sizeof(szLine) - (psz - szLine));
            pfnLogLine(pStream, "%s", szLine);
            if (bStopOnReadError)
            {
                break;
            }
            pAddress += 16;
            continue;
        }
        for (unsigned int i = 0; i < 16; i += 4)
        {
            psz += (unsigned int)SStrPrintf(psz, sizeof(szLine) - (psz - szLine), "%02X %02X %02X %02X  ", aBytes[i + 0], aBytes[i + 1],
                aBytes[i + 2], aBytes[i + 3]);
        }
        for (unsigned int j = 0; j < 16; ++j)
        {
            psz[j] = isprint(aBytes[j]) ? aBytes[j] : '.';
        }
        psz[16] = 0;
        pfnLogLine(pStream, "%s", szLine);
        pAddress += 16;
    }
}
