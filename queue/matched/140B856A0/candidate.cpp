// curl: frees the eight allocated header strings (each freed and cleared) and then the buffer set, which is emptied
// before it is freed.
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

#define Curl_safefree(ptr) do { gpfn_0000000141997548((ptr)); (ptr) = nullptr; } while (0)

struct Buffers_140BA20D0;
void sub_0000000140BA20D0(Buffers_140BA20D0* pThis);   // 0x0000000140BA20D0

static inline void FreeBuffers_140B856A0(Buffers_140BA20D0** ppBuffers)
{
    Buffers_140BA20D0* p = *ppBuffers;
    if (p)
    {
        sub_0000000140BA20D0(p);
        gpfn_0000000141997548(p);
    }
    *ppBuffers = nullptr;
}

struct Handle_140B856A0
{
    char unk0x0000[0x11A0];
    Buffers_140BA20D0* pBuffers;            // 0x11A0
    char* apStrings[8];                     // 0x11A8

    void FreeStrings();
};

// 0x0000000140B856A0
void Handle_140B856A0::FreeStrings()
{
    Curl_safefree(apStrings[0]);
    Curl_safefree(apStrings[1]);
    Curl_safefree(apStrings[2]);
    Curl_safefree(apStrings[3]);
    Curl_safefree(apStrings[4]);
    Curl_safefree(apStrings[5]);
    Curl_safefree(apStrings[6]);
    Curl_safefree(apStrings[7]);
    FreeBuffers_140B856A0(&pBuffers);
}
