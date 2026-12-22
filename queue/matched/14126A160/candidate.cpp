// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014126A160
{
    virtual ~Deletable_000000014126A160();
};

extern Deletable_000000014126A160* g_0000000141E10240;   // 0x0000000141E10240
extern Deletable_000000014126A160* g_0000000141F677D8;   // 0x0000000141F677D8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014126A160* Address_default_instance_;   // 0x0000000141E10250
extern Deletable_000000014126A160* g_0000000141F67838;   // 0x0000000141F67838
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014126A160* g_0000000141E10248;   // 0x0000000141E10248
extern Deletable_000000014126A160* g_0000000141F677F0;   // 0x0000000141F677F0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014126A160* ObjectAddress_default_instance_;   // 0x0000000141E10268
extern Deletable_000000014126A160* g_0000000141F67820;   // 0x0000000141F67820
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014126A160* g_0000000141E10230;   // 0x0000000141E10230
extern Deletable_000000014126A160* g_0000000141F67830;   // 0x0000000141F67830
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014126A160* ErrorInfo_default_instance_;   // 0x0000000141E10238
extern Deletable_000000014126A160* g_0000000141F677C8;   // 0x0000000141F677C8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014126A160* g_0000000141E10258;   // 0x0000000141E10258
extern Deletable_000000014126A160* g_0000000141F67828;   // 0x0000000141F67828
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014126A160* g_0000000141E10260;   // 0x0000000141E10260
extern Deletable_000000014126A160* g_0000000141F67848;   // 0x0000000141F67848
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x000000014126A160
void sub_000000014126A160()
{
    delete g_0000000141E10240;
    delete g_0000000141F677D8;
    delete Address_default_instance_;
    delete g_0000000141F67838;
    delete g_0000000141E10248;
    delete g_0000000141F677F0;
    delete ObjectAddress_default_instance_;
    delete g_0000000141F67820;
    delete g_0000000141E10230;
    delete g_0000000141F67830;
    delete ErrorInfo_default_instance_;
    delete g_0000000141F677C8;
    delete g_0000000141E10258;
    delete g_0000000141F67828;
    delete g_0000000141E10260;
    delete g_0000000141F67848;
}
