#include "file.hh"

#include <iostream>
#include <filesystem>
#include <unordered_map>
#include <vector>
#include <chrono>
#include <cstdint>

int main()
{

    // the path that we start at
    std::filesystem::path path {"/home/maroof/SPPTest"};
    std::vector<sistplusplus::file> files {};
    if (std::filesystem::exists(path) and std::filesystem::is_directory(path))
    {

        for (const auto& entry : std::filesystem::recursive_directory_iterator(path))
        {

            if (entry.is_regular_file())
            {

                auto file_path {entry.path()};
                auto file_size {entry.file_size()};
                auto last_write_time {std::chrono::time_point_cast<std::chrono::milliseconds>(entry.last_write_time()).time_since_epoch().count()};
            
                files.emplace_back(file_path, file_size, last_write_time);

            }
            

        }

    }
    
    for (const auto& file : files)
    {

        std::cout << file.m_path << ": " << file.m_size << " bytes, last modified @ " << file.m_last_modified << "\n";
        
    }

    return 0;

}