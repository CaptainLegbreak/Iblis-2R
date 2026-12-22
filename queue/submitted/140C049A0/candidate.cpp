
struct Object_14008B440;
void sub_000000014008B440(Object_14008B440*); // 0x000000014008B440
struct Manager;
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0(); // 0x0000000140C062C0
struct Temporary_140C049A0;
struct Record_1406AE850;
Record_1406AE850* sub_0000000140C04D00(Record_1406AE850* pThis, const Record_1406AE850* pOther); // 0x0000000140C04D00
struct Channel_140C049A0{char unknown0[0x113];bool bFlush;char unknown114[0x12A-0x114];bool bDirty;};
void sub_0000000140C04E40(Temporary_140C049A0*,Channel_140C049A0*); // 0x0000000140C04E40
void sub_0000000140C00F20(Channel_140C049A0*); // 0x0000000140C00F20
struct Manager{char unknown0[0x5162F0];Channel_140C049A0 channel;};
struct Temporary_140C049A0{char payload[0x120];bool bActive;Temporary_140C049A0(void* source):bActive(true){sub_0000000140C04D00((Record_1406AE850*)this,(const Record_1406AE850*)source);}~Temporary_140C049A0(){if(bActive)sub_000000014008B440(reinterpret_cast<Object_14008B440*>(this));}};
// 0x0000000140C049A0
void sub_0000000140C049A0(void* p){auto manager=(Manager*)sub_0000000140C062C0();auto channel=&manager->channel;{Temporary_140C049A0 temp(p);sub_0000000140C04E40(&temp,channel);}channel->bDirty=true;if(channel->bFlush)sub_0000000140C00F20((&manager->channel));}
