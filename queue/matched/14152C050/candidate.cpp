class Object_000000014152C050
{
public:
    virtual ~Object_000000014152C050();
};
extern void* Envelope_default_instance_;   // 0x0000000141E113D8
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
extern Object_000000014152C050* g_0000000141E113D0;   // 0x0000000141E113D0
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type

// 0x000000014152C050
void sub_000000014152C050()
{
    delete ((Object_000000014152C050*)Envelope_default_instance_);
    delete g_0000000141E113D0;
}
