#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

namespace TaxiDB {

class Database {
private:
    pqxx::connection* conn;
    
public:
    Database(const std::string& connstr) {
        conn = new pqxx::connection(connstr);
    }
    
    ~Database() {
        delete conn;
    }
    
    void printResult(pqxx::result& res) {
        if (res.empty()) {
            std::cout << "(0 rows)\n\n";
            return;
        }
        
        std::vector<size_t> widths(res.columns());
        for (size_t i = 0; i < res.columns(); i++)
            widths[i] = std::string(res.column_name(i)).length();
        
        for (const auto& row : res)
            for (size_t i = 0; i < res.columns(); i++)
                if (!row[i].is_null())
                    widths[i] = std::max(widths[i], row[i].as<std::string>().length());
        
        for (size_t i = 0; i < res.columns(); i++)
            std::cout << " " << std::left << std::setw(widths[i]) << res.column_name(i) << " |";
        std::cout << "\n";
        
        for (size_t i = 0; i < res.columns(); i++)
            std::cout << std::string(widths[i]+2, '-') << "+";
        std::cout << "\n";
        
        for (const auto& row : res) {
            for (size_t i = 0; i < res.columns(); i++) {
                std::string val = row[i].is_null() ? "NULL" : row[i].as<std::string>();
                std::cout << " " << std::left << std::setw(widths[i]) << val << " |";
            }
            std::cout << "\n";
        }
        std::cout << "(" << res.size() << " rows)\n\n";
    }
    
    void exec(const std::string& sql) {
        std::cout << sql << "\n\n";
        pqxx::work txn(*conn);
        pqxx::result res = txn.exec(sql);
        printResult(res);
        txn.commit();
    }
    
    void execUnsafe(const std::string& sql) {
        std::cout << sql << "\n\n";
        try {
            pqxx::work txn(*conn);
            pqxx::result res = txn.exec(sql);
            printResult(res);
            txn.commit();
        } catch (const std::exception& e) {
            std::cout << "ERROR: " << e.what() << "\n\n";
        }
    }
    
    pqxx::connection& getConn() { return *conn; }
};

} // namespace TaxiDB

#endif
