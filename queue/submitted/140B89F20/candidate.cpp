
struct Object_140481200;
void sub_0000000140481200(Object_140481200*); // 0x0000000140481200
struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0(); // 0x0000000140B8B7B0
struct OptionalRecord_140B8A790;
struct Record_14063F090;
Record_14063F090* sub_0000000140B8A690(Record_14063F090* pThis, const Record_14063F090* pOther); // 0x0000000140B8A690
struct Channel_140B89F20{char unknown0[0xF3];bool bFlush;char unknown114[0x109 - 0xF4];bool bDirty;};
void sub_0000000140B8A790(OptionalRecord_140B8A790* pA, OptionalRecord_140B8A790* pB);   // 0x0000000140B8A790
void sub_0000000140B86330(void* pArg);   // 0x0000000140B86330
struct Manager{char unknown0[0x515E40];Channel_140B89F20 channel;};
struct OptionalRecord_140B8A790{char payload[0x100];bool bActive;OptionalRecord_140B8A790(void* source):bActive(true){sub_0000000140B8A690((Record_14063F090*)this,(const Record_14063F090*)source);}~OptionalRecord_140B8A790(){if(bActive)sub_0000000140481200(reinterpret_cast<Object_140481200*>(this));}};
// 0x0000000140B89F20
void sub_0000000140B89F20(void* p){auto manager=(Manager*)sub_0000000140B8B7B0();auto channel=&manager->channel;{OptionalRecord_140B8A790 temp(p);sub_0000000140B8A790(&temp, (OptionalRecord_140B8A790*)channel);}channel->bDirty=true;if(channel->bFlush)sub_0000000140B86330((void*)((&manager->channel)));}
