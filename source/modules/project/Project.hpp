#pragma once 

#include <list>
#include <filesystem>
#include <exception>
#include <string>
#include <iostream>

class Project {
public:
    explicit Project(const char* name, const char* folder);
    ~Project();

    auto count() const -> size_t;

private:
    const char* m_projectName;
    const char* m_projectFolder;
    std::list<std::filesystem::path> m_imageList;
};