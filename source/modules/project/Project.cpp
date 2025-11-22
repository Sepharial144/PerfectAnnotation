#include "Project.hpp"

Project::Project(const char* name, const char* folder)
    : m_projectName(name)
    , m_projectFolder(folder)
{
    std::filesystem::path directory{ m_projectFolder };

    if (!std::filesystem::exists(directory)) {
        std::string message = "Directory '";
        message.append(m_projectFolder);
        message.append("' is not exist!");
        throw std::invalid_argument(message);
    }
    for (const auto& entry : std::filesystem::directory_iterator(directory)) {
        std::cout << entry.path() << std::endl;
        m_imageList.push_back(entry.path());
    }
}

size_t Project::count() const { return m_imageList.size(); }

Project::~Project()
{

}