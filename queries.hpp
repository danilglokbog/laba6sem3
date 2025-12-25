#ifndef QUERIES_HPP
#define QUERIES_HPP

#include "database.hpp"

namespace TaxiDB {

// ЗАПРОС 1: Топ-5 водителей (INNER JOIN 3 таблицы)
void query1_TopDrivers(Database& db) {
    std::cout << "-- ЗАПРОС 1: Топ-5 водителей по рейтингу (INNER JOIN)\n";
    db.exec(R"(
SELECT d.full_name, d.rating, d.status,
       cm.brand || ' ' || cm.model_name AS auto,
       cm.class, c.license_plate
FROM drivers d
INNER JOIN cars c ON d.car_id = c.car_id
INNER JOIN car_models cm ON c.model_id = cm.model_id
ORDER BY d.rating DESC
LIMIT 5)");
}

// ЗАПРОС 2: Статистика по районам (GROUP BY, HAVING, COUNT, AVG, SUM)
void query2_DistrictStats(Database& db) {
    std::cout << "-- ЗАПРОС 2: Статистика по районам (GROUP BY, HAVING, агрегатные функции)\n";
    db.exec(R"(
SELECT dis.name AS district,
       COUNT(*) AS trips,
       ROUND(AVG(t.price)::numeric, 2) AS avg_price,
       SUM(t.price) AS total
FROM trips t
INNER JOIN districts dis ON t.from_district = dis.district_id
GROUP BY dis.district_id, dis.name
HAVING COUNT(*) >= 2
ORDER BY COUNT(*) DESC)");
}

// ЗАПРОС 3: Пассажиры с дорогими поездками (подзапрос)
void query3_HighPaying(Database& db) {
    std::cout << "-- ЗАПРОС 3: Пассажиры с поездками дороже средней (подзапрос)\n";
    db.exec(R"(
SELECT p.full_name, p.phone, t.price
FROM passengers p
INNER JOIN trips t ON p.passenger_id = t.passenger_id
WHERE t.price > (SELECT AVG(price) FROM trips)
ORDER BY t.price DESC)");
}

// ЗАПРОС 4: Загруженность водителей (LEFT JOIN)
void query4_DriverWorkload(Database& db) {
    std::cout << "-- ЗАПРОС 4: Загруженность водителей (LEFT JOIN, COUNT, SUM)\n";
    db.exec(R"(
SELECT d.full_name, d.rating,
       COUNT(t.trip_id) AS trips,
       COALESCE(SUM(t.price), 0) AS income
FROM drivers d
LEFT JOIN trips t ON d.driver_id = t.driver_id
GROUP BY d.driver_id, d.full_name, d.rating
ORDER BY trips DESC)");
}

// ЗАПРОС 5: Бизнес-водители онлайн (WHERE, IN)
void query5_BusinessDrivers(Database& db) {
    std::cout << "-- ЗАПРОС 5: Бизнес/Премиум водители онлайн (WHERE, IN)\n";
    db.exec(R"(
SELECT d.full_name, d.phone, d.rating, cm.class
FROM drivers d
INNER JOIN cars c ON d.car_id = c.car_id
INNER JOIN car_models cm ON c.model_id = cm.model_id
WHERE d.status = 'online'
  AND cm.class IN ('Бизнес', 'Премиум'))");
}

// ИНЪЕКЦИЯ 1: OR 1=1 (обход авторизации)
void injection1_OrBypass(Database& db, const std::string& login, const std::string& password) {
    std::cout << "-- ИНЪЕКЦИЯ 1: OR 1=1 (обход авторизации)\n";
    std::string sql = "SELECT driver_id, full_name, phone, password_hash FROM drivers "
                      "WHERE phone = '" + login + "' AND password_hash = '" + password + "'";
    db.execUnsafe(sql);
}

// ИНЪЕКЦИЯ 2: UNION (кража данных из другой таблицы)
void injection2_Union(Database& db, const std::string& district_id) {
    std::cout << "-- ИНЪЕКЦИЯ 2: UNION (кража данных)\n";
    std::string sql = "SELECT district_id::text, name FROM districts WHERE district_id = " + district_id;
    db.execUnsafe(sql);
}

// ИНЪЕКЦИЯ 3: Comment -- (обход условий)
void injection3_Comment(Database& db, const std::string& driver_id) {
    std::cout << "-- ИНЪЕКЦИЯ 3: Comment -- (обход условий)\n";
    std::string sql = "SELECT driver_id, full_name, status FROM drivers "
                      "WHERE driver_id = " + driver_id + " AND status = 'inactive'";
    db.execUnsafe(sql);
}

// ИНЪЕКЦИЯ 4: Stacked queries (несколько команд)
void injection4_Stacked(Database& db, const std::string& search) {
    std::cout << "-- ИНЪЕКЦИЯ 4: Stacked queries\n";
    std::string sql = "SELECT passenger_id, full_name, email FROM passengers "
                      "WHERE full_name LIKE '%" + search + "%'";
    db.execUnsafe(sql);
}

// ИНЪЕКЦИЯ 5: Blind SQL Injection
void injection5_Blind(Database& db, const std::string& trip_id) {
    std::cout << "-- ИНЪЕКЦИЯ 5: Blind SQL Injection\n";
    std::string sql = "SELECT trip_id, driver_id, price, status FROM trips WHERE trip_id = " + trip_id;
    db.execUnsafe(sql);
}

} // namespace TaxiDB

#endif
