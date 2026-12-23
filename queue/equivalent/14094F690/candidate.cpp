template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0
struct String_140035890;
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
void* Open(void* pThis, void* ppOut, const char* szFile);   // 0x000000014094FC80
void Release(void* pObject);   // 0x00000001408F7D90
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
struct Text_14094F690
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};
// A path: a string with room for 154 characters of its own; the top bit of the capacity marks that buffer.
struct Path_14094F690
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    __forceinline Path_14094F690(const char* pText, unsigned long long n)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x9A;
        bNotOwned = 1;
        aBuffer[0] = 0;
        sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), n);
        if (n)
            memcpy(pData, pText, n);
        pData[n] = '\0';
        nSize = n;
    }
    __forceinline ~Path_14094F690()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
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
    __forceinline void Append(const char* pText, unsigned long long nLength) { sub_000000014005F130(reinterpret_cast<String_140035890*>(this), pText, nLength); }
};
struct Handle_14094F690
{
    void* p;

    Handle_14094F690() {}
    ~Handle_14094F690()
    {
        if (p)
            Release(p);
    }
    Handle_14094F690& operator=(Handle_14094F690&& t)
    {
        if (p)
            Release(p);
        p = t.p;
        t.p = nullptr;
        return *this;
    }
};
struct Object_14094F690
{
    void* pVtbl;                            // 0x000
    Text_14094F690 tName;                   // 0x008
    char unk020[0xE0];
    Handle_14094F690 tTimelines;            // 0x100

    void sub_000000014094F690();
};

// Opens the timelines that sit beside the object's file, and keeps them.
// 0x000000014094F690
void Object_14094F690::sub_000000014094F690()
{
    Path_14094F690 tPath(tName.pData, tName.nSize);
    tPath.RemoveExtension();
    tPath.Append(".timelines", 10);
    Handle_14094F690 tOpened;
    tTimelines = static_cast<Handle_14094F690&&>(*static_cast<Handle_14094F690*>(Open(reinterpret_cast<char*>(sub_000000014085BA30()) + 0x16258, &tOpened, tPath.pData)));
}
