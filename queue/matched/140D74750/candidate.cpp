struct Object_140D74750
{
    virtual ~Object_140D74750();
};

extern Object_140D74750* LevelLandmarkReached_default_instance_;   // 0x0000000141DEB8D8
extern void* LevelLandmarkReached_reflection_;   // 0x0000000141F64D90

// 0x0000000140D74750
void sub_0000000140D74750()
{
    delete LevelLandmarkReached_default_instance_;
    delete (Object_140D74750*)LevelLandmarkReached_reflection_;
}
