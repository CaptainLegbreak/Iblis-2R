void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct SaveFile_140759840
{
    char pad00[0x20];
    const char* szName;                     // 0x20
};
struct SaveResult_140759840
{
    int eTask;                              // 0x00
    int eResult;                            // 0x04
    SaveFile_140759840* pFile;              // 0x08
    char pad10[0x20];
    int eMountMode;                         // 0x30
};
struct SaveContainer_140759840
{
    const char* szName;                     // 0x00
};

inline const char* GetTaskName(int eTask)
{
    switch (eTask)
    {
    case 0: return "LoadFileAsync";
    case 1: return "LoadContainerAsync";
    case 2: return "SaveContainerAsync";
    }
    return "Unknown Task";
}
inline const char* GetResultName(int eResult)
{
    switch (eResult)
    {
    case 0: return "Success";
    case 2: return "OutOfMemory";
    case 3: return "OutOfMounts";
    case 4: return "FileSystemOutOfSpace";
    case 5: return "ResourceBusy";
    case 6: return "ResourceNotFound";
    case 7:
    case 8: return "ResourceCollision";
    case 9: return "ResourceCorrupted";
    case 10: return "SaveServiceNotReady";
    case 11: return "MalformedSaveOperation";
    case 12: return "UserServiceNotReady";
    case 13: return "UserMismatch";
    case 14: return "Unknown";
    }
    return "Other";
}
inline const char* GetMountModeName(int eMode)
{
    switch (eMode)
    {
    case 0: return "Invalid";
    case 1: return "None";
    case 2: return "ReadOnly";
    case 3: return "ReadWriteExisting";
    case 4: return "ReadWriteCreate";
    }
    return "Unknown";
}

// Logs a save operation that failed: its task, result, container, mount mode and file.
// 0x0000000140759840
void sub_0000000140759840(const SaveContainer_140759840* pContainer, const SaveResult_140759840* pResult, const char* szOperation)
{
    const char* const szFile = pResult->pFile ? pResult->pFile->szName : "Save file is not valid or absent in this operation";
    const char* const szMode = GetMountModeName(pResult->eMountMode);
    const char* const szContainer = pContainer->szName;
    const char* const szResult = GetResultName(pResult->eResult);
    const char* const szTask = GetTaskName(pResult->eTask);
    sub_0000000140B57020("SaveOperation", 4, "<>", 0,
        "\nFailed Save Operation: %s\nFailureResult\n{\n\tTask: %s\n\tResult: %s\n\tContainer: %s\n\tMount Mode: %s\n\tSave File: %s\n}",
        szOperation, szTask, szResult, szContainer, szMode, szFile);
}
