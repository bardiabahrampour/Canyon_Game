#include "Resource.h"
#include "Common.h"
#include <set>

// WARNING: INI STUFF THROW EXCEPTIONSSSS!!!!!

std::string ResourceManager::GetResourceDir(std::string resource)
{
    return this->resource_map.at(resource);
}

/*
    Basically reads every possible resource from
    resource.ini and loads them into a big map
    BUT:    everything is organized like this:

    ini             ResourceManager.resource_map
    [section]       {"section.key","value"}
    key = value
*/
void ResourceManager::Init(std::string file)
{
    try {
        inih::INIReader source { file };

        const auto sections = source.Sections();

        for (const auto& section : sections) {
            for (const auto& entry : source.Get(section)) {
                const std::string key = section + "." + entry.first;

                resource_map.insert({ key, entry.second });
            }
        }

    } catch (const std::runtime_error& e) {
        _log::error("ResourceManager FATAL ERROR: {}", e.what());
        throw;
    }
}