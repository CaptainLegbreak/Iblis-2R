// What a pipeline state is made from.
struct Key_1409EE860
{
    unsigned char aKinds[7];                // 0x00
    unsigned int nMask;                     // 0x08
    unsigned char bFirst;                   // 0x0C
    unsigned char bSecond;                  // 0x0D
    float aValues[4];                       // 0x10
};
// FNV-1a over the bytes of a value; a float's bytes are read from the hasher's own memory.
struct Hasher_1409EE860
{
    union
    {
        float f;
        unsigned long long nAll;
    };

    template <class T> __forceinline unsigned long long Bytes(unsigned long long nHash, const T& tValue) const
    {
        const unsigned char* const p = (const unsigned char*)&tValue;
        for (unsigned long long i = 0; i < sizeof(T); ++i)
        {
            nHash ^= p[i];
            nHash *= 0x100000001B3ull;
        }
        return nHash;
    }
    __forceinline unsigned long long Add(unsigned long long nHash, unsigned char nValue) { return Bytes(nHash, nValue); }
    __forceinline unsigned long long Add(unsigned long long nHash, unsigned int nValue) { return Bytes(nHash, nValue); }
    __forceinline unsigned long long Add(unsigned long long nHash, float fValue)
    {
        f = fValue;
        if (f == -0.0f)
            f = 0.0f;
        const unsigned char* p = (const unsigned char*)&f;
        unsigned long long n = 4;
        while (n--)
            nHash = (nHash ^ *p++) * 0x100000001B3ull;
        return nHash;
    }
};

// Hashes a key field by field; both zeros of a float count as the same value.
// 0x00000001409EE860
unsigned long long sub_00000001409EE860(const Key_1409EE860& tKey, Hasher_1409EE860 tHasher)
{
    unsigned long long nHash = 0xCBF29CE484222325ull;
    nHash = tHasher.Add(nHash, tKey.aKinds[0]);
    nHash = tHasher.Add(nHash, tKey.aKinds[1]);
    nHash = tHasher.Add(nHash, tKey.aKinds[2]);
    nHash = tHasher.Add(nHash, tKey.aKinds[3]);
    nHash = tHasher.Add(nHash, tKey.aKinds[4]);
    nHash = tHasher.Add(nHash, tKey.aKinds[5]);
    nHash = tHasher.Add(nHash, tKey.aKinds[6]);
    nHash = tHasher.Add(nHash, tKey.nMask);
    nHash = tHasher.Add(nHash, tKey.bFirst);
    nHash = tHasher.Add(nHash, tKey.bSecond);
    nHash = tHasher.Add(nHash, tKey.aValues[0]);
    nHash = tHasher.Add(nHash, tKey.aValues[1]);
    nHash = tHasher.Add(nHash, tKey.aValues[2]);
    nHash = tHasher.Add(nHash, tKey.aValues[3]);
    return nHash;
}
