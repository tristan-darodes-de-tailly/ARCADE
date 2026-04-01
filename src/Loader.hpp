/*
** EPITECH PROJECT, 2024
** arcade
** File description:
** Loader
*/

#ifndef LOADER
    #define LOADER

    #include <dlfcn.h>
    #include <iostream>
    #include <stdexcept>
    #include <string>

template<typename T>
class DLLoader {
    std::string _path;
    void *libHandle;
    T *(*createInstance)();

public:
    DLLoader(const std::string& path, const std::string& createSymbolName) : _path(path), libHandle(nullptr) {
        libHandle = dlopen(_path.c_str(), RTLD_LAZY);
        if (!libHandle) {
            throw std::runtime_error(dlerror());
        }
        createInstance = (T *(*)())dlsym(libHandle, createSymbolName.c_str());
        if (!createInstance) {
            throw std::runtime_error(dlerror());
        }
    }

    void closeLib()
    {
        if (libHandle != nullptr)
            dlclose(libHandle); 
    }

    ~DLLoader()
    {
        // closeLib();
    }

    T *getInstance() {
        return createInstance();
    }
};

#endif