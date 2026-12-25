#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18
};
// The library's string stream: a stream with a virtual ios base over a buffer that writes into a string.
struct StreamBuffer
{
    StreamBuffer() : pGetStart(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutStart(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    char* pGetStart;    // 0x08
    char* pGet;         // 0x10
    char* pGetEnd;      // 0x18
    char* pPutStart;    // 0x20
    char* pPut;         // 0x28
    char* pPutEnd;      // 0x30
};
struct StringBuffer : StreamBuffer   // vtable 0x0000000141645A68
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001402DD0C0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD430

    String GetText()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
        return String(tText.pData, tText.nSize);
    }

    String tText;   // 0x38
    int nMode;      // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001402D97C0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141645B18
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD600
};
extern const char g_00000001416A5050[];   // 0x00000001416A5050
struct __declspec(novtable) StringStream : OutStream   // vtable 0x00000001416A5050
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline StringStream() : OutStream(&tBuffer), tBuffer(SetVtable()) {}
    __forceinline int SetVtable()
    {
        *(const void**)static_cast<IosBase*>(this) = g_00000001416A5050;
        return 0x10;
    }
    ~StringStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C04BB0

    StringBuffer tBuffer;   // 0x08
};

struct Array_14106FEC0;
struct Array_141070150;
struct Array_14005CC40;
struct Map_140084B00;
struct D2Object14107D840Strc;
struct Owner;
struct Session_14107D6A0;
struct Object_14107D4E0;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
void sub_000000014107D3C0(Owner* pOwner);   // 0x000000014107D3C0
void sub_000000014107D840(D2Object14107D840Strc* pObject);   // 0x000000014107D840
void sub_000000014107D4E0(Object_14107D4E0** ppObject);   // 0x000000014107D4E0
void sub_000000014107D6A0(const void* pUnused, Session_14107D6A0* pSession);   // 0x000000014107D6A0

struct Handlers_1410797A0
{
    char aData[0x18];

    ~Handlers_1410797A0()
    {
        sub_000000014106FEC0((Array_14106FEC0*)this);
        sub_0000000141070150((Array_141070150*)this);
    }
};
struct Base_1410797A0
{
    virtual ~Base_1410797A0() {}

    void* p08;                              // 0x08
    Handlers_1410797A0 tHandlers;           // 0x10
};
struct SessionPointer
{
    SessionPointer();
    Session_14107D6A0* p;                   // 0x00
    ~SessionPointer()
    {
        if (p)
            sub_000000014107D6A0(nullptr, p);   // the value of the unused first argument isn't known
    }
};
struct ObjectPointer
{
    Object_14107D4E0* p;                    // 0x00
    ~ObjectPointer()
    {
        sub_000000014107D4E0(&p);
    }
};
struct Interface_1410797A0
{
    virtual void Destroy(int nFlags);
};
struct InterfacePointer
{
    Interface_1410797A0* p;                 // 0x00
    ~InterfacePointer()
    {
        if (p)
            p->Destroy(1);
    }
};
struct RecordPointer
{
    RecordPointer();
    D2Object14107D840Strc* p;               // 0x00
    ~RecordPointer()
    {
        if (D2Object14107D840Strc* const pRecord = p)
        {
            sub_000000014107D840(pRecord);
            GetAllocator()->Free(pRecord);
        }
    }
};
struct Strings { char aData[0x18]; ~Strings() { sub_000000014005CC40((Array_14005CC40*)this); } };
struct Nodes { char aData[0x20]; ~Nodes() { sub_000000014107D3C0((Owner*)this); } };
struct Names { char aData[0x20]; ~Names() { sub_0000000140084B00((Map_140084B00*)this); } };

struct Client_1410797A0 : Base_1410797A0
{
    Client_1410797A0();
    ~Client_1410797A0() override {}

    SessionPointer tSession;                // 0x028
    ObjectPointer tObject;                  // 0x030
    char pad038[0x10];
    InterfacePointer tInterface;            // 0x048
    char pad050[0x08];
    String tName;                           // 0x058
    RecordPointer tRecord;                  // 0x080
    char pad088[0x08];
    StringStream tStream;                   // 0x090
    Strings tStrings;                       // 0x118
    Nodes tNodes;                           // 0x130
    Names tNames;                           // 0x150
    String tAddress;                        // 0x170
    String tToken;                          // 0x198

};
static_assert(sizeof(Client_1410797A0) == 0x1C0, "offsets");

// The constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared).
Client_1410797A0::Client_1410797A0() {}

// The client's deleting destructor: tears every member down in reverse order and frees the object when bit 0 is set.
// 0x00000001410797A0 thunk vdtor:Client_1410797A0
