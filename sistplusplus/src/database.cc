#include "database.hh"

#include <stdexcept>

namespace sistplusplus
{

    namespace
    {
        constexpr const char* schema_sql
        { R"sql(

            PRAGMA journal_mode = WAL;
            CREATE TABLE IF NOT EXISTS files
            (
                path     TEXT PRIMARY KEY,
                size     INTEGER NOT NULL,
                mtime_ms INTEGER NOT NULL
            );

        )sql" };

        constexpr const char* add_sql
        { R"sql(

            INSERT INTO files (path, size, mtime_ms) VALUES (?1, ?2, ?3)
            ON CONFLICT (path) DO UPDATE SET
                size = excluded.size,
                mtime_ms = excluded.mtime_ms;

        )sql" };

        constexpr const char* search_sql
        { R"sql(

            SELECT path, size, mtime_ms FROM files
            WHERE path LIKE ?1 ESCAPE '\'
            ORDER BY path;

        )sql" };

        void check(int result, ::sqlite3* db)
        {

            if (result != SQLITE_OK)
            {
                throw std::runtime_error(::sqlite3_errmsg(db));
            }

        }

        // Resets a statement on scope exit, even if an exception is thrown
        struct reset_guard
        {
            ::sqlite3_stmt* stmt;
            ~reset_guard() { ::sqlite3_reset(stmt); }
        };
    }

    database::database(const std::filesystem::path& db_path)
    {

        // The destructor does not run if the constructor throws, so clean up here
        try
        {
            const auto utf8 {db_path.u8string()};
            check(::sqlite3_open(reinterpret_cast<const char*>(utf8.c_str()), &m_db), m_db);
            check(::sqlite3_busy_timeout(m_db, 5000), m_db);
            check(::sqlite3_exec(m_db, schema_sql, nullptr, nullptr, nullptr), m_db);
            check(::sqlite3_prepare_v2(m_db, add_sql, -1, &m_add_statement, nullptr), m_db);
            check(::sqlite3_prepare_v2(m_db, search_sql, -1, &m_search_statement, nullptr), m_db);
        }
        catch (...)
        {
            ::sqlite3_finalize(m_add_statement);
            ::sqlite3_finalize(m_search_statement);
            ::sqlite3_close(m_db);
            throw;
        }

    }

    database::~database()
    {

        ::sqlite3_finalize(m_add_statement);
        ::sqlite3_finalize(m_search_statement);
        ::sqlite3_close(m_db);  // rolls back any uncommitted transaction

    }

    void database::begin()
    {

        check(::sqlite3_exec(m_db, "BEGIN;", nullptr, nullptr, nullptr), m_db);

    }

    void database::commit()
    {

        check(::sqlite3_exec(m_db, "COMMIT;", nullptr, nullptr, nullptr), m_db);

    }

    void database::add_file(const sistplusplus::file& record)
    {

        const reset_guard guard {m_add_statement};
        const auto path {record.m_path.u8string()};

        check(::sqlite3_bind_text(m_add_statement, 1, reinterpret_cast<const char*>(path.c_str()), -1, SQLITE_TRANSIENT), m_db);
        check(::sqlite3_bind_int64(m_add_statement, 2, static_cast<::sqlite3_int64>(record.m_size)), m_db);
        check(::sqlite3_bind_int64(m_add_statement, 3, record.m_last_modified_ms), m_db);

        if (::sqlite3_step(m_add_statement) != SQLITE_DONE)
        {
            throw std::runtime_error(::sqlite3_errmsg(m_db));
        }

    }

    std::vector<sistplusplus::file> database::search(std::string_view term)
    {

        // treat %, _ and \ in the term as ordinary characters
        std::string pattern {"%"};

        for (const char c : term)
        {
            if (c == '%' || c == '_' || c == '\\')
            {
                pattern += '\\';
            }

            pattern += c;
        }

        pattern += '%';

        const reset_guard guard {m_search_statement};
        check(::sqlite3_bind_text(m_search_statement, 1, pattern.c_str(), -1, SQLITE_TRANSIENT), m_db);

        std::vector<sistplusplus::file> results {};
        int step {};

        while ((step = ::sqlite3_step(m_search_statement)) == SQLITE_ROW)
        {
            const auto* path {reinterpret_cast<const char8_t*>(::sqlite3_column_text(m_search_statement, 0))};

            results.emplace_back(
                std::filesystem::path {path},
                static_cast<size_t>(::sqlite3_column_int64(m_search_statement, 1)),
                ::sqlite3_column_int64(m_search_statement, 2));
        }

        if (step != SQLITE_DONE)
        {
            throw std::runtime_error(::sqlite3_errmsg(m_db));
        }

        return results;

    }

} // sistplusplus