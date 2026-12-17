struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80{int nId;};
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push,1)
struct Packet{unsigned char command,type;int id,value;unsigned char flags;unsigned short a,b,c,d,e;};
#pragma pack(pop)
// 0x000000014035D980
void sub_000000014035D980(Target_14035EB80*target,unsigned char type,int id,unsigned short a,unsigned short b,int value,unsigned short c,unsigned short d,unsigned short e,unsigned char flags,int alternate){Packet packet;packet.command=alternate?0x9a:0x4d;packet.type=type;packet.id=id;packet.a=a;packet.b=b;packet.value=value;packet.c=c;packet.d=d;packet.flags=flags;packet.e=e;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}
