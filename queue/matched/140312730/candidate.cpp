struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930{int nId;};
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
#pragma pack(push,1)
struct Packet{unsigned char command,type;int id,value;unsigned char flags;unsigned short a,b,c,d,e;};
#pragma pack(pop)
// 0x0000000140312730
void sub_0000000140312730(Target_140313930*target,unsigned char type,int id,unsigned short a,unsigned short b,int value,unsigned short c,unsigned short d,unsigned short e,unsigned char flags,int alternate){Packet packet;packet.command=alternate?0x9a:0x4d;packet.type=type;packet.id=id;packet.a=a;packet.b=b;packet.value=value;packet.c=c;packet.d=d;packet.flags=flags;packet.e=e;if(target){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}}
