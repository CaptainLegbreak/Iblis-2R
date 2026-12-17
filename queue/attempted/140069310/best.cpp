#include <string.h>
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct String_14006BE20
{
    union
    {
        struct
        {
            unsigned int nLength;           // 0x00
            unsigned int nPad;              // 0x04
            unsigned long long nPointer;    // 0x08 (low 48 bits)
        };
        struct
        {
            char aInline[0x0D];             // 0x00
            signed char nInlineSpare;       // 0x0D
            unsigned short wFlags;          // 0x0E
        };
    };

    unsigned short IsInline() const { return wFlags & 0x1000; }
    unsigned int GetLength() const { return IsInline() ? 13 - nInlineSpare : nLength; }
    const char* GetData() const { return IsInline() ? aInline : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
};

static __declspec(noinline) bool sub_000000014006BE20(const String_14006BE20*, const String_14006BE20*);
// Compares two small-buffer strings for equality: lengths first, then the same buffer, then the bytes.
// 0x000000014006BE20
static bool sub_000000014006BE20(const String_14006BE20* pLeft, const String_14006BE20* pRight)
{
    unsigned int nLength = pLeft->GetLength();
    if (nLength != pRight->GetLength())
        return false;
    const char* pLeftData = pLeft->GetData();
    const char* pRightData = pRight->GetData();
    if (pLeftData == pRightData)
        return true;
    return memcmp(pLeftData, pRightData, nLength) == 0;
}

void sub_000000014005F410(); // 0x000000014005F410
inline void Destroy_140069310(String_14006BE20* s){
 // non-original: physical RCX receiver adapter for the canonical empty erased destructor.
 reinterpret_cast<void(*)(String_14006BE20*)>(sub_000000014005F410)(s);
}
inline void Move_140069310(String_14006BE20* a,String_14006BE20* b){if(a!=b){Destroy_140069310(a);memcpy(a,b,16);reinterpret_cast<unsigned short*>(b)[7]=0;}}
struct Pair_140069310 {String_14006BE20 first,second;void Move(Pair_140069310& b){Move_140069310(&first,&b.first);Move_140069310(&second,&b.second);}void Destroy(){Destroy_140069310(&second);Destroy_140069310(&first);}};
struct Owner_140069310 {
 unsigned count,pad;unsigned long long data;
 Pair_140069310* Begin(){return (Pair_140069310*)(data&0xffffffffffffull);}
 Pair_140069310* End(){return Begin()+count;}
 Pair_140069310* Find(const String_14006BE20& key){auto p=Begin(),end=End();for(;p!=end;++p)if(sub_000000014006BE20(&key,&p->first))break;return p;}
 bool Erase(Pair_140069310* current){if(current==End())return false;auto last=Begin()+(count-1);if(count>1&&current!=last)current->Move(*last);else current->Destroy();--count;return true;}
};
// 0x0000000140069310
bool sub_0000000140069310(Owner_140069310* self,const char* text){
 String_14006BE20 key{};reinterpret_cast<unsigned short*>(&key)[7]=0x405;key.nPointer=(key.nPointer&0xffff000000000000ull)|(unsigned long long)text;key.nLength=(unsigned)strlen(text);
 return self->Erase(self->Find(key));
}
