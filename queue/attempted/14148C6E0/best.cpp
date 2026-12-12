extern "C" unsigned long long _byteswap_uint64(unsigned long long v);
#pragma intrinsic(_byteswap_uint64)
struct Obj { char pad[0x38]; const unsigned long long* words; };

// 0x000000014148C6E0
void sub_000000014148C6E0(const Obj* o, unsigned long long* out)
{
    const unsigned long long* src = o->words;
    unsigned long long n = 4;
    do
    {
        *out++ = _byteswap_uint64(*src++);
    } while (--n);
}
