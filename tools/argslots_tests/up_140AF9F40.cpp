// The source of a function that waits for tools/argslots.py, for tools/argslots_test.py.
void sub_0000000140AEF300(void* pMetrics, void* pSource, const char* szName, void* pTags, float fValue);   // 0x0000000140AEF300
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
int sub_0000000140748930(char* szBuffer, const char* szFormat, ...);   // 0x0000000140748930

struct _EXCEPTION_RECORD
{
    unsigned int ExceptionCode;             // 0x00
    unsigned int ExceptionFlags;            // 0x04
    _EXCEPTION_RECORD* ExceptionRecord;     // 0x08
    void* ExceptionAddress;                 // 0x10
    unsigned int NumberParameters;          // 0x18
    unsigned long long ExceptionInformation[15];   // 0x20
};

struct _EXCEPTION_POINTERS
{
    _EXCEPTION_RECORD* ExceptionRecord;
    void* ContextRecord;
};

// The exception filter around reads from a mapped container: an in-page error inside the mapping is handled (retried)
// up to three times; anything else, or a fourth in-page error, is logged and counted and left to the next handler.
// 0x0000000140AF9F40
int sub_0000000140AF9F40(_EXCEPTION_POINTERS* pPointers, unsigned long long nBase, unsigned int nSize, unsigned int nAttempts, void* pMetrics)
{
    _EXCEPTION_RECORD* pRecord = pPointers->ExceptionRecord;
    const char* szName;
    char szBuffer[128];
    if (pRecord->ExceptionCode == 0xC0000006 && pRecord->ExceptionInformation[1] >= nBase && pRecord->ExceptionInformation[1] < nBase + nSize)
    {
        if (nAttempts >= 3)
        {
            sub_0000000140B57020("casc", 4, "<>", 0, "Exhausted 'IN_PAGE_ERROR' handling attempts.");
            szName = "dynamic_container.structured_exception.in_page_error.retries_failed";
        }
        else
            return 1;
    }
    else
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Unable to handle exception. Code: '%u'", pRecord->ExceptionCode);
        sub_0000000140748930(szBuffer, "%s.%u", "dynamic_container.structured_exception.in_page_error.unhandled", pRecord->ExceptionCode);
        szName = szBuffer;
    }
    // the callee reads neither its second nor its fourth argument, so what the original passed isn't known
    sub_0000000140AEF300(pMetrics, nullptr, szName, nullptr, 1.0f);
    return 0;
}
