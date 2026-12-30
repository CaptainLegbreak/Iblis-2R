 
void* sub_000000014063D720();   // 0x000000014063D720

// A list that is made when it is first needed.
struct List_140651840
{
    void* p00;                              // 0x00
    int nCount;                             // 0x08
};
struct ListPointer_140651840
{
    List_140651840* p;                      // 0x00

    int Count() const { return p ? p->nCount : 0; }
};
struct Friends_140651840
{
    ListPointer_140651840 tFirst;           // 0x0000
    char a08[8];
    int nSecond;                            // 0x0010
    char a14[0x14];
    int nThird;                             // 0x0028
    char a2C[0x13B8 - 0x2C];
    ListPointer_140651840 tFourth;          // 0x13B8
    ListPointer_140651840 tFifth;           // 0x13C0
};
inline const Friends_140651840& GetLists() { return *(const Friends_140651840*)sub_000000014063D720(); }

// A page that shows one of the lists, or all of them one after another, each with a line for its name and shown or folded.
struct Page_140651840
{
    char a000[0x200];
    int nKind;                              // 0x200
    char a204[0x84];
    bool aShown[5];                         // 0x288

    int sub_0000000140651840() const;   // 0x0000000140651840
};

// Gives the number of lines on the page.
// 0x0000000140651840
int Page_140651840::sub_0000000140651840() const
{
    switch (nKind)
    {
    case 0:
        return GetLists().tFirst.Count();
    case 1:
        return GetLists().nSecond;
    case 2:
        return GetLists().nThird;
    case 3:
        return GetLists().tFourth.Count();
    case 5:
    {
        int nLines = 4;
        if (aShown[0])
            nLines += GetLists().tFirst.Count();
        if (aShown[1])
            nLines += GetLists().nSecond;
        if (aShown[2])
            nLines += GetLists().nThird;
        if (aShown[3])
            nLines += GetLists().tFourth.Count();
        if (aShown[4])
            nLines += GetLists().tFifth.Count();
        return nLines;
    }
    default:
        return 0;
    }
}
