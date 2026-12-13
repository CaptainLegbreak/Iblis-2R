// ICU RegexMatcher::reset() (Unicode licence): resets the region, anchoring and look bounds to the whole input,
// then resetPreserveRegion().
typedef long long int64_t;
typedef signed char UBool;

struct RegexMatcher_140AC7570
{
    char aPad00[0x30];
    int64_t fInputLength;       // 0x30
    char aPad38[8];
    int64_t fRegionStart;       // 0x40
    int64_t fRegionLimit;       // 0x48
    int64_t fAnchorStart;       // 0x50
    int64_t fAnchorLimit;       // 0x58
    int64_t fLookStart;         // 0x60
    int64_t fLookLimit;         // 0x68
    int64_t fActiveStart;       // 0x70
    int64_t fActiveLimit;       // 0x78
    UBool fTransparentBounds;   // 0x80
    UBool fAnchoringBounds;     // 0x81
    UBool fMatch;               // 0x82
    char aPad83[5];
    int64_t fMatchStart;        // 0x88
    int64_t fMatchEnd;          // 0x90
    int64_t fLastMatchEnd;      // 0x98
    int64_t fAppendPosition;    // 0xA0
    UBool fHitEnd;              // 0xA8
    UBool fRequireEnd;          // 0xA9
    char aPadAA[0x62];
    int fTime;                  // 0x10C
    int fTickCounter;           // 0x110

    void resetPreserveRegion()
    {
        fMatchStart = 0;
        fMatchEnd = 0;
        fLastMatchEnd = -1;
        fAppendPosition = 0;
        fMatch = 0;
        fHitEnd = 0;
        fRequireEnd = 0;
        fTime = 0;
        fTickCounter = 10000;
    }

    RegexMatcher_140AC7570& reset();
};

// 0x0000000140AC7570
RegexMatcher_140AC7570& RegexMatcher_140AC7570::reset()
{
    fRegionStart = 0;
    fRegionLimit = fInputLength;
    fActiveStart = 0;
    fActiveLimit = fInputLength;
    fAnchorStart = 0;
    fAnchorLimit = fInputLength;
    fLookStart = 0;
    fLookLimit = fInputLength;
    resetPreserveRegion();
    return *this;
}
