template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_14005CEA0;
void sub_000000014005CEA0(String_14005CEA0* pString, unsigned long long nRequired);   // 0x000000014005CEA0
struct String_1400357E0;
String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void* Open(void* pThis, void* ppOut, const char* szFile);   // 0x00000001408DE350
void Release(void* pObject);   // 0x00000001408869A0
// iblis: differs the object is its argument

// The dot that starts a file name's extension, or the end of the path. A dot that starts the name doesn't count.
__forceinline const char* FindExtension(const char* szPath)
{
    const char* pDot = nullptr;
    bool bNameStart = true;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
        {
            pDot = nullptr;
            bNameStart = true;
        }
        else if (*szPath == '.' && !bNameStart)
            pDot = szPath;
        else
            bNameStart = false;
    }
    return pDot ? pDot : szPath;
}

__forceinline const unsigned long long& Min(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
// The value unchanged (non-original: it only keeps the compiler from reordering the sum; the loop leaves no code).
template<typename T>
__forceinline T Settled(const T& tValue)
{
    T tCopy = tValue;
    for (int nOnce = 1; nOnce; --nOnce) {}
    return tCopy;
}
struct Text_1408DDD60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};
// A path: a string with room for 154 characters of its own; the top bit of the capacity marks that buffer.
struct Path_1408DDD60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    __forceinline Path_1408DDD60(const char* pText, unsigned long long n)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x9A;
        bNotOwned = 1;
        aBuffer[0] = 0;
        sub_000000014005CEA0(reinterpret_cast<String_14005CEA0*>(this), n);
        if (n)
            memcpy(pData, pText, n);
        pData[n] = '\0';
        nSize = n;
    }
    __forceinline ~Path_1408DDD60()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    __forceinline void Erase(const unsigned long long& nAt, unsigned long long nCount)
    {
        const unsigned long long nErase = nCount < nSize - nAt ? nCount : nSize - nAt;
        if (nErase)
        {
            const unsigned long long nNew = nSize - nErase;
            const unsigned long long nMove = nNew - nAt;
            if (nMove)
                memmove(pData + nAt, (&AtA(pData, nAt)) + nErase, nMove);
            pData[nNew] = 0;
            nSize = nNew;
        }
    }
    __forceinline void RemoveExtension()
    {
        const char* const pExtension = FindExtension(pData);
        Erase(pExtension - pData, Settled(pData - pExtension) + nSize);
    }
    __forceinline void Append(const char* pText, unsigned long long nLength) { sub_000000014005EEE0(reinterpret_cast<String_1400357E0*>(this), pText, nLength); }
};
struct Handle_1408DDD60
{
    void* p;

    Handle_1408DDD60() {}
    ~Handle_1408DDD60()
    {
        if (p)
            Release(p);
    }
    Handle_1408DDD60& operator=(Handle_1408DDD60&& t)
    {
        if (p)
            Release(p);
        p = t.p;
        t.p = nullptr;
        return *this;
    }
};
struct Object_1408DDD60
{
    void* pVtbl;                            // 0x000
    Text_1408DDD60 tName;                   // 0x008
    char unk020[0xE0];
    Handle_1408DDD60 tTimelines;            // 0x100

    void sub_00000001408DDD60();
};

// Opens the timelines that sit beside the object's file, and keeps them.
// 0x00000001408DDD60
void Object_1408DDD60::sub_00000001408DDD60()
{
    Path_1408DDD60 tPath(tName.pData, tName.nSize);
    tPath.RemoveExtension();
    tPath.Append(".timelines", 10);
    Handle_1408DDD60 tOpened;
    tTimelines = static_cast<Handle_1408DDD60&&>(*static_cast<Handle_1408DDD60*>(Open(reinterpret_cast<char*>(sub_00000001407EA880()) + 0x16258, &tOpened, tPath.pData)));
}
