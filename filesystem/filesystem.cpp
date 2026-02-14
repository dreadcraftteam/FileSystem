//============== By DREADCRAFT, all rights reserved! ===============//
//
// Main file for filesystem library
// 
//==================================================================//

#include "stdio.h"
#include "stdlib.h"

#include <sys/stat.h>
#include <sys/types.h>
#include <fstream>
#include <cstring>
#include <cerrno>

#include "filesystem/filesystem.h"
#include "filesystem_consts.h"

#ifdef _WIN32
    #include <direct.h>
    #include <fileapi.h>

    #define MKDIR(path) _mkdir(path)
    #define RMDIR(path) _rmdir(path)
    #define REMOVE(path) remove(path)
    #define RENAME(old, new) rename(old, new)
#elif __linux__
    #include <unistd.h>
    #include <sys/stat.h>

    #define MKDIR(path) mkdir(path, 0755)
    #define RMDIR(path) rmdir(path)
    #define REMOVE(path) remove(path)
    #define RENAME(old, new) rename(old, new)
#endif

/* For working with modules (.dll, .so) */
FileSys_Module* FileSys_Module::Load(const char* path)
{
    if (!path) return nullptr;

    FileSys_Module* module = new FileSys_Module();

#ifdef _WIN32
    module->handle = LoadLibraryA(path);
    if (!module->handle)
    {
        delete module;
        return nullptr;
    }
#elif __linux__
    module->handle = dlopen(path, RTLD_NOW);
    if (!module->handle)
    {
        delete module;
        return nullptr;
    }
#endif

    return module;
}

void FileSys_Module::GetSymbol(const char* symbol)
{
    if (!handle || !symbol) return;

#ifdef _WIN32
    GetProcAddress(handle, symbol);
#elif __linux__
    dlsym(handle, symbol);
#endif
}

void FileSys_Module::Close(FileSys_Module* module)
{
    if (!module || !module->handle) return;

#ifdef _WIN32
    FreeLibrary(module->handle);
#elif __linux__
    dlclose(module->handle);
#endif

    module->handle = nullptr;
    delete module;
}

/* Main class with functions for working with files */
void FileSys::CreateDir(const char* name)
{
    if (!name) return;
    MKDIR(name);
}

void FileSys::CreateFile(const char* name)
{
    if (!name) return;
    std::ofstream file(name);
    file.close();
}

void FileSys::RemoveDir(const char* name)
{
    if (!name) return;
    RMDIR(name);
}

void FileSys::RemoveFile(const char* name)
{
    if (!name) return;
    REMOVE(name);
}

void FileSys::Copy(const char* from, const char* to)
{
    if (!from || !to) return;

    std::ifstream source(from, std::ios::binary);
    std::ofstream dest(to, std::ios::binary);

    dest << source.rdbuf();

    source.close();
    dest.close();
}

void FileSys::Move(const char* from, const char* to)
{
    if (!from || !to) return;
    RENAME(from, to);
}

void FileSys::Remove(const char* name)
{
    if (!name) return;
    REMOVE(name);
}

void FileSys::Rename(const char* from, const char* to)
{
    if (!from || !to) return;
    RENAME(from, to);
}

void FileSys::Write(const char* path, const char* info)
{
    if (!path || !info) return;

    std::ofstream file(path);
    file << info;
    file.close();
}

char FileSys::Read(const char* path)
{
    if (!path) return '\0';

    std::ifstream file(path);
    if (!file.is_open()) return '\0';

    char buffer[2] = { 0 };
    file.read(buffer, 1);
    file.close();

    return buffer[0];
}

/* Getting information of files */
bool FileSys_Info::isFileExists()
{
    // TODO
    return false;
}

bool FileSys_Info::isDirectory()
{
    // TODO
    return false;
}

bool FileSys_Info::isFile()
{
    // TODO
    return false;
}

bool FileSys_Info::isSymlink()
{
    // TODO
    return false;
}

extern "C" BaseInterface* CreateInterface(const char* interfaceName, int* returnCode)
{
    InterfaceReg* pCur = InterfaceReg::s_pInterfaceReg;

    while (pCur)
    {
        if (strcmp(pCur->m_pName, interfaceName) == 0)
        {
            if (returnCode)
                *returnCode = 0; // OK
            return pCur->m_CreateFn();
        }
        pCur = pCur->m_pNext;
    }

    if (returnCode)
        *returnCode = 1; // FAILED

    return nullptr;
}

static InterfaceReg g_FileSystemModule([]() -> BaseInterface* { return new FileSystemModule(); }, "IFileSystem001");

BaseInterface* LoadModuleAndGetInterface(const char* modulePath, const char* interfaceName)
{
    FileSys_Module* module = new FileSys_Module();
    FileSys_Module* loadedModule = module->Load(modulePath);

    if (!loadedModule)
    {
        delete module;
        return nullptr;
    }

#ifdef _WIN32
    CreateInterfaceFn fn = (CreateInterfaceFn)GetProcAddress((HMODULE)loadedModule->GetHandle(), "CreateInterface");
#elif __linux__
    CreateInterfaceFn fn = (CreateInterfaceFn)dlsym(loadedModule->GetHandle(), "CreateInterface");
#endif

    if (!fn)
    {
        module->Close(loadedModule);
        return nullptr;
    }

    int returnCode = 0;
    BaseInterface* pInterface = fn(interfaceName, &returnCode);

    if (!pInterface || returnCode != 0)
    {
        module->Close(loadedModule);
        return nullptr;
    }

    return pInterface;
}