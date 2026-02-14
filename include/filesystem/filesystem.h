//============== By DREADCRAFT, all rights reserved! ===============//
//
// Header for filesystem library
// 
// FileSystem library supports these OS:
// - Windows
// - Linux
//
//==================================================================//

#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include "stdio.h"
#include "stdlib.h"

#ifdef _WIN32
	#include <Windows.h>
#elif __linux__
	#include <dlfcn.h>
#endif

/* For working with modules (.dll, .so) */
class FileSys_Module
{
private:
#ifdef _WIN32
	HMODULE handle;
#elif __linux__
	void* handle;
#endif

public:
	FileSys_Module* Load(const char* path);

	void GetSymbol(const char* symbol);
	void Close(FileSys_Module* module);

#ifdef _WIN32
	HMODULE GetHandle() const { return handle; }
#elif __linux__
	void* GetHandle() const { return handle; }
#endif
};

/* Main class with functions for working with files */
class FileSys
{
public:
	/* Create and remove */
	static void CreateDir(const char* name);
	static void CreateFile(const char* name);

	static void RemoveDir(const char* name);
	static void RemoveFile(const char* name);

	/* Other operations */
	static void Copy(const char* from, const char* to);
	static void Move(const char* from, const char* to);

	static void Remove(const char* name);

	static void Rename(const char* from, const char* to);

	/* Read/write files */
	static void Write(const char* path, const char* info);
	static char Read(const char* path);
};

/* Getting information of files */
class FileSys_Info
{
	bool isFileExists();
	bool isDirectory();
	bool isFile();
	bool isSymlink();
};

/* Interface system */
class BaseInterface
{
public:
	~BaseInterface() {}
	const char* GetName();
	int GetVersion(void);
};

class IFileSystem : public BaseInterface
{
public:
	bool Init(void);
	void Shutdown(void);
	void* OpenFile(const char* filename, const char* mode);
	void CloseFile(void* file);
	int Read(void* buffer, int size, void* file);
	int Write(const void* buffer, int size, void* file);
};

typedef BaseInterface* (*CreateInterfaceFn)(const char* interfaceName, int* returnCode);

class InterfaceReg
{
public:
	typedef BaseInterface* (*InstantiateInterfaceFn)();

	InterfaceReg(InstantiateInterfaceFn fn, const char* pName)
	{
		m_CreateFn = fn;
		m_pName = pName;
		m_pNext = s_pInterfaceReg;
		s_pInterfaceReg = this;
	}

	InstantiateInterfaceFn m_CreateFn;
	const char* m_pName;
	InterfaceReg* m_pNext;

	static InterfaceReg* s_pInterfaceReg;
};

InterfaceReg* InterfaceReg::s_pInterfaceReg = nullptr;

class FileSystemModule : public IFileSystem
{
private:
    bool m_bInitialized;

public:
    FileSystemModule() : m_bInitialized(false) {}

    const char* GetName()
    {
        return "FileSystem Module";
    }

    int GetVersion()
    {
        return 1;
    }

    bool Init()
    {
        m_bInitialized = true;
        return true;
    }

    void Shutdown()
    {
        m_bInitialized = false;
    }

    void* OpenFile(const char* filename, const char* mode)
    {
        if (!m_bInitialized || !filename || !mode)
            return nullptr;

        FILE* file = fopen(filename, mode);

        return static_cast<void*>(file);
    }

    void CloseFile(void* file)
    {
        if (!file)
            return;

        fclose(static_cast<FILE*>(file));
    }

    int Read(void* buffer, int size, void* file)
    {
        if (!buffer || !file)
            return 0;

        return fread(buffer, 1, size, static_cast<FILE*>(file));
    }

    int Write(const void* buffer, int size, void* file)
    {
        if (!buffer || !file)
            return 0;

        return fwrite(buffer, 1, size, static_cast<FILE*>(file));
    }
};

#endif // FILESYSTEM_H