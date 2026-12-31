#include "file.hh"
#include "database.hh"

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
    sistplusplus::database db {"index.db"};

    std::vector<sistplusplus::file> files {};
    if (std::filesystem::exists(path) and std::filesystem::is_directory(path))
    {

        for (const auto& entry : std::filesystem::recursive_directory_iterator(path))
        {

            if (entry.is_regular_file())
            {

                auto file_path {entry.path()};
                auto file_size {entry.file_size()};
                auto system_time {std::chrono::clock_cast<std::chrono::system_clock>(entry.last_write_time())};
                auto last_write_time {std::chrono::duration_cast<std::chrono::milliseconds>(system_time.time_since_epoch()).count()};
            
                files.emplace_back(file_path, file_size, last_write_time);

            }
            

        }

    }
    
    db.begin();
    for (const auto& file : files)
    {

        db.add_file(file);
        
    }
    db.commit();

    return 0;

}