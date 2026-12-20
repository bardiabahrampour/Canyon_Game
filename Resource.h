#pragma once

#include "ini.h"
#include <map>
#include <string>
#include <exception>

class ResourceManagerException : public std::runtime_error {
public:
    ResourceManagerException(const std::string& what)
        : std::runtime_error("ResourceManager Exception: " + what)
    {
    }
};


class ResourceManager {
    std::unordered_map<std::string, std::string> resource_map;

public:
    std::string GetResourceDir(std::string resource);
    void Init(std::string file);
};
