// ICU's RuleBasedBreakIterator::isBoundary, with utext_previous32From inlined (icu4c/source/common/rbbi.cpp, utext.cpp).
typedef signed char UBool;
typedef unsigned short UChar;
typedef int UChar32;

struct UText;
struct UTextFuncs
{
    int tableSize;                          // 0x00
    int reserved1;                          // 0x04
    int reserved2;                          // 0x08
    int reserved3;                          // 0x0C
    void* clone;                            // 0x10
    long long (*nativeLength)(UText* ut);   // 0x18
    UBool (*access)(UText* ut, long long nativeIndex, UBool forward);   // 0x20
    void* extract;                          // 0x28
    void* replace;                          // 0x30
    void* copy;                             // 0x38
    long long (*mapOffsetToNative)(const UText* ut);   // 0x40
    int (*mapNativeIndexToUTF16)(const UText* ut, long long nativeIndex);   // 0x48
};
struct UText
{
    unsigned int magic;                     // 0x00
    int flags;                              // 0x04
    int providerProperties;                 // 0x08
    int sizeOfStruct;                       // 0x0C
    long long chunkNativeLimit;             // 0x10
    int extraSize;                          // 0x18
    int nativeIndexingLimit;                // 0x1C
    long long chunkNativeStart;             // 0x20
    int chunkOffset;                        // 0x28
    int chunkLength;                        // 0x2C
    const UChar* chunkContents;             // 0x30
    const UTextFuncs* pFuncs;               // 0x38
};
void sub_0000000140A64800(UText* ut, long long nativeIndex);   // 0x0000000140A64800
// iblis: differs ICU's utext_setNativeIndex takes the text and a 64-bit index, and the caller here passes all 64 bits
UChar32 sub_0000000140A64A60(UText* ut);   // 0x0000000140A64A60

// non-original: the calls through the tables read the function into a local first, as the original's code does
inline long long utext_nativeLength(UText* ut)
{
    long long (*const pfnNativeLength)(UText*) = ut->pFuncs->nativeLength;
    return pfnNativeLength(ut);
}
inline UBool Access(UText* ut, long long index, UBool forward)
{
    UBool (*const pfnAccess)(UText*, long long, UBool) = ut->pFuncs->access;
    return pfnAccess(ut, index, forward);
}
inline int MapNativeIndexToUTF16(UText* ut, long long index)
{
    int (*const pfnMap)(const UText*, long long) = ut->pFuncs->mapNativeIndexToUTF16;
    return pfnMap(ut, index);
}
inline long long MapOffsetToNative(UText* ut)
{
    long long (*const pfnMap)(const UText*) = ut->pFuncs->mapOffsetToNative;
    return pfnMap(ut);
}
inline UChar32 utext_previous32From(UText* ut, long long index)
{
    UChar32 cPrev;
    if (index <= ut->chunkNativeStart || index > ut->chunkNativeLimit)
    {
        if (!Access(ut, index, 0))
            return -1;
    }
    else if (index - ut->chunkNativeStart <= (long long)ut->nativeIndexingLimit)
    {
        ut->chunkOffset = (int)(index - ut->chunkNativeStart);
    }
    else
    {
        ut->chunkOffset = MapNativeIndexToUTF16(ut, index);
        if (ut->chunkOffset == 0 && !Access(ut, index, 0))
            return -1;
    }
    ut->chunkOffset--;
    cPrev = ut->chunkContents[ut->chunkOffset];
    if ((cPrev & 0xFFFFF800) == 0xD800)
    {
        sub_0000000140A64800(ut, index);
        cPrev = sub_0000000140A64A60(ut);
    }
    return cPrev;
}
#define UTEXT_GETNATIVEINDEX(ut) \
    ((ut)->chunkOffset <= (ut)->nativeIndexingLimit ? (ut)->chunkNativeStart + (ut)->chunkOffset : MapOffsetToNative(ut))

struct RuleBasedBreakIterator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual int first();                    // 0x48
    virtual int last();                     // 0x50
    virtual int previous();
    virtual int next();
    virtual int current() const;
    virtual int next(int n);
    virtual int following(int offset);      // 0x78

    char aData[0x140];                      // 0x008
    UText* fText;                           // 0x148

    UBool sub_0000000140A7A810(int offset);
};
// 0x0000000140A7A810
UBool RuleBasedBreakIterator::sub_0000000140A7A810(int offset)
{
    if (offset == 0)
    {
        first();
        return 1;
    }
    if (offset == (int)utext_nativeLength(fText))
    {
        last();
        return 1;
    }
    if (offset < 0)
    {
        first();
        return 0;
    }
    if (offset > utext_nativeLength(fText))
    {
        last();
        return 0;
    }
    utext_previous32From(fText, offset);
    int backOne = (int)UTEXT_GETNATIVEINDEX(fText);
    typedef int (*FollowingFn)(RuleBasedBreakIterator*, int);
    const FollowingFn pfnFollowing = (*reinterpret_cast<const FollowingFn* const*>(this))[15];
    UBool result = pfnFollowing(this, backOne) == offset;
    return result;
}
