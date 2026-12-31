#ifndef SISTPP_FILE_HH
#define SISTPP_FILE_HH

#include <filesystem>

namespace sistplusplus
{

    struct file
    {

        file(std::filesystem::path path, size_t file_size, int64_t last_modified_since_epoch) : 
            m_path {path}, m_size {file_size}, m_last_modified {last_modified_since_epoch} {}
            
        std::filesystem::path m_path {};
        size_t m_size {};
        int64_t m_last_modified {};

    };

} // sistplusplus

#endif // SISTPP_FILE_HH