// 0x000000014140D070  clears a text buffer and its state

struct sub_000000014140D070_Inner
{
    char pad[8];
};

struct sub_000000014140D070_Text
{
    void* pUnused00;                    // 0x00
    char* pData;                        // 0x08
    long long nLength;                  // 0x10
    char pad18[0x18];
    unsigned int nState : 8;            // 0x30
    unsigned int nUnused30 : 24;
    int nUnused34;                      // 0x34
    void* pCurrent;                     // 0x38
    sub_000000014140D070_Inner tInner;  // 0x40
};

void sub_00000001407245B0(sub_000000014140D070_Inner* pInner);   // 0x00000001407245B0

// 0x000000014140D070
void sub_000000014140D070(sub_000000014140D070_Text* pText)
{
    pText->pCurrent = nullptr;
    sub_00000001407245B0(&pText->tInner);
    pText->nState = 0;
    pText->pData[0] = '\0';
    pText->nLength = 0;
}
