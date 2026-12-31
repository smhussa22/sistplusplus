#ifndef SISTPP_FILE_HH
#define SISTPP_FILE_HH

#include <filesystem>

namespace sistplusplus
{

    // represents any kind of file on the computer
    struct file
    {

        file(std::filesystem::path path, size_t file_size, int64_t last_modified_since_epoch_ms) : 
            m_path {path}, m_size {file_size}, m_last_modified_ms {last_modified_since_epoch_ms} {}
            
        std::filesystem::path m_path {};
        size_t m_size {};
        int64_t m_last_modified_ms {};

    };

} // sistplusplus

#endif // SISTPP_FILE_HH