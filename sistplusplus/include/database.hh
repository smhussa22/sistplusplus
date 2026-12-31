#ifndef SISTPP_DATABASE_HH
#define SISTPP_DATABASE_HH

#include "sqlite3.h"

#include "file.hh"

#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace sistplusplus
{

    class database
    {
    public:

        // opens or creates the database at the given path.
        // throws on failure.
        explicit database(const std::filesystem::path& file);

        // closes the database, discarding any uncommitted transaction.
        ~database();

        database(const database&) = delete;
        database& operator=(const database&) = delete;

        // starts a transaction, used to batch many inserts.
        void begin();

        // saves everything written since begin().
        void commit();

        // inserts a file, or updates it if the path is already stored.
        void add_file(const sistplusplus::file& record); 

        // returns files whose path contains the term.
        [[nodiscard]] std::vector<sistplusplus::file> search(std::string_view term);

    private:
        ::sqlite3* m_db {nullptr};                    // the open connection
        ::sqlite3_stmt* m_add_statement {nullptr};    // prepared insert/update
        ::sqlite3_stmt* m_search_statement {nullptr}; // prepared search
        
    };

}

#endif // SISTPP_DATABASE_HH